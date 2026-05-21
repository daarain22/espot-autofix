/*<RBHead>
 ************************************************************************* 
 *                                                                       * 
 *                      ROBERT BOSCH GMBH                                * 
 *                          STUTTGART                                    * 
 *                                                                       * 
 *          Alle Rechte vorbehalten - All rights reserved                * 
 *                                                                       * 
 ************************************************************************* 
																		    
 ************************************************************************* 
 *    Administrative Information (automatically filled in by eASEE)      * 
 ************************************************************************* 
 *	
 * $Filename__:$ 
 * 
 * $Author____:$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User______:$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name______:$ 
 * $Variant___:$ 
 * $Revision__:$ 
 * $Type______:$ 
 * $State_____:$ 
 * $Generated_:$ 
 ************************************************************************* 
 * 
 * $UniqueName:$ 
 * $Component_:$ 
 * 
 * 
 ************************************************************************* 
 * List Of Changes 
 * 
 * $History$ 
 * 
 ************************************************************************* 
 </RBHead>*/

 /**************************************************************************************************
 *
 * Description : Converter load Data (Conv_LdData):
 *               This process has the following functions:
 *
 *
 * 1) In Conv_LdData using the code word Conv_trqLdActv_CW and the
 *    bit position CONV_CONVACTV the flag Conv_bConvActv is set.
 *    With this flag the converter Conv_LdCalc (converter
 *    load calculation) and Conv_LdData are activated or
 *    deactivated.
 *
 * 2) It receives the engine temperature from CoETM
 *    (engine thermal management coordinator) and converter
 *    temperature from CAN to make a temperature point
 *    distribution and provides it for the process Conv_LdCalc
 *
 * 3) It calculates temperature dependent parameters for time
 *    debouncing, torque load and torque reserve from the
 *    temperature point distribution defined above and sends
 *    them as send messages to the process Conv_LdCalc.
 *
 * 4) It receives the information whether brake pedal is pressed or not
 *    from BrkPed_SetData (component brake pedal) to
 *    calculate a temperature dependent factor and sends it to the
 *    process Conv_LdCalc_Proc.
 *
 * 5) It calculates the flags for:
 *
 *        - turbine speed calculation,
 *        - torque load filtering,
 *        - torque load modeling or torque load from CAN,
 *        - torque pump calculation, when lever in neutral position ,
 *        - additional torque reserve calculation, when lever is active or not and
 *        - additional torque reserve, when brake is set or ended.
 *
 *    It sends all above mentioned flags as messages to the process Conv_LdCalc.
 *
 * component of: Vehicle
 *
 **************************************************************************************************/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"


/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "srvx.h"
#include "dsm.h"

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "conv_msg.h"

#include "conv_lddata_dat.h"


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void Conv_LdData_Proc_Ini(void);
void Conv_LdData_Proc(void);


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

 /* Declaration of Debounce structure  */
 static SrvX_DebounceState_t stateConvBrkDeb;    /* Debounce structure for Brake status          */

/**
 ***************************************************************************************************
 * Description :  Initialise all exported messages.
 *
 * Input messages:
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
void Conv_LdData_Proc_Ini(void)
{
    Conv_bConvActv             = SrvB_GetBit(Conv_trqLdActv_CW, CONV_CONVACTV_BP);
    Conv_bTrqLdCan             = 0 ;
    Conv_bTrbnSpdCan           = 0 ;
    Conv_bTrqLdFlt             = 0 ;
    Conv_bTrqResvBrkEnd        = 0 ;
    Conv_bTrqResvLvrOff        = 0 ;
    Conv_bCalc				   = 0 ;
    
    #if (TRQCONVLDMOD_SY > 0)   
       Conv_bGearOff              = 0 ;
       Conv_facOilTempDepTrqPmp   = Conv_facDfl_C;

    #endif
    
 
    Conv_trqLdRevLvrPos        = Conv_trqDfl_C;
    Conv_trqLdLvrPosNeutr      = Conv_trqDfl_C;
    Conv_tiTempDepRevLvrDebPos = Conv_tiDfl_C;
    Conv_tiTempDepLvrDebPos    = Conv_tiDfl_C;
    Conv_tiTempDepRevLvrDebNeg = Conv_tiDfl_C;
    Conv_tiTempDepLvrDebNeg    = Conv_tiDfl_C;
    Conv_trqResvTempDep        = Conv_trqDfl_C;
    Conv_trqLdTempDepLim       = Conv_trqDfl_C;

    SrvX_DebounceInit(&stateConvBrkDeb , 0,0);
}

/**
 ***************************************************************************************************
 * Description :  Refer Above
 *
 * Input messages :
 *
 * Output messages:
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 *
 ***************************************************************************************************
 */
void Conv_LdData_Proc(void)
{
    /* local variables */
    sint32 dGrpCurInd;
    sint16 tOilBuf;
    sint16 facOilTempDepTrqPmp;
    uint8 bOilTemp;
    uint8 bConvActv;
    uint8 stBrkPedRaw;
    uint8 stBrkPedDeb;

    /* Initialisation of locals */
    tOilBuf             = 0 ;
    bOilTemp            = 0 ;
    dGrpCurInd          = 0 ;
    stBrkPedRaw         = 0 ;
    stBrkPedDeb         = 0 ;
    facOilTempDepTrqPmp = 0 ;

    if( (SrvB_GetBit(Conv_trqLdActv_CW, CONV_CONVACTV_BP)) != FALSE )
    {
        bConvActv = 1;  /* converter/clutch is active */

        /* TRUE--> Torque load via CAN FALSE --->Torque load modelled */
        Conv_bTrqLdCan = SrvB_GetBit(Conv_trqLd_CW, CONV_TRQLDCAN_BP);

        /* TRUE--->Turbine speed via CAN FAlSE----> Turbine Speed modelled */
        Conv_bTrbnSpdCan = SrvB_GetBit(Conv_trqLd_CW, CONV_NTRBNCAN_BP);

        /* TRUE--->Converter Oil temp FAlSE----> Motor Oil temp */
        bOilTemp = SrvB_GetBit(Conv_trqLd_CW, CONV_TOIL_BP);

        #if (TRQCONVLDMOD_SY > 0) 
           /* TRUE--->Torque load =0,if gear off FAlSE----> calculate always torque load */
           Conv_bGearOff = SrvB_GetBit(Conv_trqLd_CW, CONV_GEAROFF_BP);
        #endif
   
        /* TRUE--->Torque load filtered FAlSE----> Torque load unfiltered */
        Conv_bTrqLdFlt = SrvB_GetBit(Conv_trqLd_CW, CONV_TRQLDFLT_BP);

        /* TRUE--->calculate Resv trq for lever off FAlSE----> No trq Resv for Lever Off */
        Conv_bTrqResvLvrOff = SrvB_GetBit(Conv_trqLd_CW, CONV_TRQRESVLVROFF_BP);

        /* TRUE--->Turbine speed via CAN FAlSE----> Turbine Speed modelled */
        Conv_bTrqResvBrkEnd = SrvB_GetBit(Conv_trqLd_CW, CONV_TRQRESVBRKEND_BP);

        /* TRUE--->calculation of torque load and torque reserve  FAlSE----> no calculation */
		Conv_bCalc = SrvB_GetBit(Conv_trqLd_CW, CONV_CALC_BP);

        /* If no error is detected & Boiltemp is set */
        if( (DSM_GetDscPermission(FId_ConvLdOilTemp)) && (bOilTemp) )
        {
            tOilBuf = Gbx_tOilConv;
        }
        else
        {
            tOilBuf = TS_tClntEngOut;
        }

        /* update the measuring points */
        Conv_tOilBuf_mp = tOilBuf;

        /* Calculate the group curve index value */
        dGrpCurInd = SrvX_DistrSearchS16(tOilBuf, Conv_tPntDST_AXIS[0], &Conv_tPntDST_AXIS[1] );


        Conv_tiTempDepRevLvrDebPos = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_tiRevLvrOn_GCUR );

        Conv_tiTempDepLvrDebPos    = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_tiTempDepLvrOn_GCUR );

        Conv_tiTempDepRevLvrDebNeg = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_tiRevLvrOff_GCUR );

        Conv_tiTempDepLvrDebNeg    = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_tiTempDepLvrOff_GCUR );

        Conv_trqLdRevLvrPos        = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_trqLdRevLvrPos_GCUR );

        Conv_trqLdLvrPosNeutr      = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_trqLdLvrPosNeutr_GCUR );

        #if (TRQCONVLDMOD_SY > 0)
           if(BRKPED_ACTV == VehMot_stBrkPed)
           {
               stBrkPedRaw = 1;
           }
 
           /* debounce the brake status signal */
           stBrkPedDeb = SrvX_Debounce(stBrkPedRaw, &stateConvBrkDeb, &Conv_BrkDebP, DT);
   
   
           /* if brake is debounced to true */
           if(stBrkPedDeb != FALSE)
           {
               /* gear bx clutch opened in drive mode */
               facOilTempDepTrqPmp = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_facClthOpnd_GCUR );
           }
           else
           {
               /* gear bx clutch closed in drive mode */
               facOilTempDepTrqPmp = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_facClthClsd_GCUR );
           }
   
           /* update the message */
           Conv_facOilTempDepTrqPmp   = facOilTempDepTrqPmp;
        #endif

        Conv_trqResvTempDep        = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_trqResvTempDep_GCUR );

        Conv_trqLdTempDepLim       = SrvX_IpoGroupCurveS16(dGrpCurInd ,Conv_trqLdTempDepLim_GCUR );

        /* Stack variable tOilBuf_s16 written in to Message Conv_tOil */
        Conv_tOil                  = tOilBuf;

        Conv_trqLosDfftl           = SrvX_IpoMapS16S16((sint32)GlbDa_vXFlt,(sint32)Conv_tOil,Conv_trqLosDfftl_map);
    }
    else
    {
        bConvActv = 0;
    }

    /* update the message */
    Conv_bConvActv = bConvActv;
}

