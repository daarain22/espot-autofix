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

/***************************************************************************************************
 *
 * Description :
 *               This process receives the flag Conv_bConvActv from Conv_LdData
 *               (converter load data). With this message it is
 *               informed whether the converter has to be activated or deactivated.
 *
 *               If the flag Conv_bConvActv is true, then this process calculates
 *               the following steps:
 *
 *
 *               1) To calculate the turbine speed message, it receives:
 *                  - the flag for turbine speed calculation from Conv_LdData,
 *                  - the state of grip transmission from Tra_Grip (grip transmission),
 *                  - velocity and wheel circumference from GlbDa (global data ),
 *                  - rear axle ratio from BrkPed (Brake Pedal) and
 *                  - gear transmission ratio from Tra_GearInfo (transmission gear
 *                    information) or
 *                  - turbine speed from CAN.
 *
 *               2) To calculate the modeled torque pump, it receives the
 *                  the following messages:
 *                  - the flag for torque pump calculation from Conv_LdData,
 *                  - oil temperature dependent factor from Conv_LdData,
 *                  - stationary speed from Eng_VF and
 *                  - oil temperature dependent last loads from Conv_LdData
 *                    to build torque load offset.
 *
 *               3) To calculate the torque pump from CAN, it receives the
 *                  the following messages:
 *                   - the flag for torque pump calculation from Conv_LdData and
 *                   - the torque pump from CAN.
 *
 *               4) After the calculation of torque pump it calculates the
 *                  torque load and torque reserve messages.
 *
 *
 *
 * component of: Conv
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
 * Public Includes
 ***************************************************************************************************
 */
 
#include "srvb.h"
#include "srvx.h"
#include "dsm.h"

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "conv_msg.h"

#include "conv_ldcalc_dat.h"
 /* Only due to DAMOS error for parameter "conv_lddata_dat.h" included */
#include "conv_lddata_dat.h"

/* start of system constant check */
#ifndef TRQCONVLDMOD_SY
  #error >>>> TRQCONVLDMOD_SY not defined!
#endif
/* end of system constant check */

/* Process prototypes */

void Conv_LdCalc_Proc_Ini(void);
void Conv_LdCalc_Proc(void);

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__pt__10ms__RAM__x32__START
 static sint32 trqLdPT1;                     /* State of PT1 Filter */
 static sint32 rTraGearPT1;                  /* State of PT1 Filter */
 static sint32 trqResvAddPT1;                /* State of PT1 Filter */
 static sint32 trqResvPT1;                   /* State of PT1 Filter */
__PRAGMA_USE__pt__10ms__RAM__x32__END


__PRAGMA_USE__pt__10ms__RAM__x8__START
 static uint8  bLvrPosDebRD;                 /* flag for debounced lever state */
__PRAGMA_USE__pt__10ms__RAM__x8__END

 /*
 ***************************************************************************************************
 * Description :    Initialization  for Conv_LdCalc_Proc
 *                  The init process Conv_LdCalc_Ini initializes all own messages.
 *
 *
 * Input messages:
 *                 Conv_trqLdLvrPosNeutr :torque load  when actual lever position neutral
 *                 PT_rTraGear           :Transmission torque ratio
 *                 Conv_trqResvTempDep   :temperature dependent torque reserve
 *
 *
 * Output messages:Conv_trqLd       : torque load from converter
 *                 Conv_trqResv     : torque reserve from converter
 *                 Conn_nTrbn       : turbine speed from converter
 *                 Conv_bTrqResv    : flag for reverse lever state from converter
 *                 Conv_trqLdPreFlt : pre filtered torque load from converter
 *                 Conv_bRevLvrPos  : flag for building torque reserve from converter
 *
 *                 Conv_nTrbnMod    : modelled turbine speed
 *                 Conv_nTrbnOld    : old turbine speed
 *                 Conv_trqLdFlt    : filtered torque load
 *                 Conv_trqLdMod    : torque load calculation modelled
 *
 ***************************************************************************************************
 */

void Conv_LdCalc_Proc_Ini(void)
{
    /* Setting state for PT1 Filter */
    SrvX_PT1SetState(&trqLdPT1, Conv_trqLdLvrPosNeutr);

    /* Setting state for PT1 Filter */
    SrvX_PT1SetState(&rTraGearPT1, PT_rTraGear);

    /* Setting state for PT1 Filter */
    SrvX_PT1SetState(&trqResvAddPT1,Conv_trqResvTempDep);

    /* Setting state for PT1 Filter */
    SrvX_PT1SetState(&trqResvPT1, Conv_trqLdLvrPosNeutr);

    /* old turbine speed initialized */
    Conv_nTrbnOld = Conv_nTrbn_C;

    /*  initializing export message */
    Conv_nTrbn = Conv_nTrbn_C;

    /* modelled turbine speed initialized */
    Conv_nTrbnMod = Conv_nTrbn_C;



    /*  initializing export message */
    Conv_bRevLvrPos = FALSE;


    /* flag for debounced lever state initialized */
    bLvrPosDebRD = FALSE;

    /*  initializing export message */
    Conv_bTrqResv  = FALSE;

    #if(TRQCONVLDMOD_SY > 0)
        /* torque load calculation modelled initialized */
        Conv_trqLdMod = Conv_trqDfl_C;
    #endif

    /*filtered torque load initialized */
    Conv_trqLdFlt = Conv_trqDfl_C;

    /* torque load from converter initialized */
    Conv_trqLd = Conv_trqDfl_C;

    /* torque reserve from converter initialized */
    Conv_trqResv = Conv_trqDfl_C;

    /*  initializing export message */
    Conv_trqLdPreFlt = Conv_trqDfl_C ;

}


 /*
 ***************************************************************************************************
 * Description :  This process receives the flag Conv_bConvActv from Conv_LdData
 *               (converter load data). With this message it is
 *               informed whether the converter has to activated or deactivated.
 *               If the flag Conv_bConvActv is true, then this process calculates
 *               its send messages.
 *
 *
 * Input messages:
 *                   Conv_bConvActv             :flag  whether converter active or not
 *                   Conv_bGearOff              :flag for torque load when gear off
 *                   Conv_bTrbnSpdCan           :flag for turbine speed calculation via CAN
 *                   Conv_bTrqLdCan             :flag for torque load via CAN
 *                   Conv_bTrqLdFlt             :flag for filter torque load
 *                   Conv_bTrqResvBrkEnd        :flag for torque reserve calculation when brake ends
 *                   Conv_bTrqResvLvrOff        :flag for torque reserve calculation when lever off
 *                   Conv_bCalc                 :flag for torque load and torque reserve calculation
 *                   Conv_facOilTempDepTrqPmp   :oil temperature dependent factor for pump wheel
 *                                               torque calculation
 *                   Conv_tiTempDepLvrDebNeg    :time for debouncing temperature dependent lever off
 *                   Conv_tiTempDepLvrDebPos    :time for debouncing temperature dependent lever on
 *                   Conv_tiTempDepRevLvrDebNeg :time for debouncing temperature dependent reverse
 *                                               lever off
 *                   Conv_tiTempDepRevLvrDebPos :time for debouncing temperature dependent reverse
 *                                               lever on
 *                   Conv_trqLdLvrPosNeutr      :torque load  when actual lever position neutral
 *                   Conv_trqLdRevLvrPos        :torque load  when  reverse lever active
 *                   Conv_trqLdTempDepLim       :temperature dependent value for limiting
 *                                               torque load
 *                   Conv_trqResvTempDep        :temperature dependent torque reserve
 *                   Gbx_nTrbn                  :
 *                   Gbx_trqConvLos             :Torque los due to Conversion from Framemanager
 *                   Gbx_stGearLvr              :Gear lever position information
 *                   GlbDa_lWhlCirc             :Value of wheel circumference
 *                   GlbDa_vXFlt                :Velocity request Filtered
 *                   Tra_numGear                :Current gear number
 *                   PT_rTraGear                :Transmission torque ratio
 *                   PT_stConvGrip              :Converter grip state
 *                   PT_stTraGrip               :Transmission grip state
 *                   PT_stTraType               :Transmission state
 *                   TS_tClntEngOut             :The coolant temperature at engine outlet
 *                   VehMot_rTrqDfftl           :Torque ratio of Differential
 *                   VehMot_stBrkPed            :Information brake pedal pressed
 *
 *
 * Output messages:  Conv_trqLd       : torque load from converter
 *                   Conv_trqResv     : torque reserve from converter
 *                   Conn_nTrbn       : turbine speed from converter
 *                   Conv_bTrqResv    : flag for reverse lever state from converter
 *                   Conv_trqLdPreFlt : pre filtered torque load from converter
 *                   Conv_bRevLvrPos  : flag for building torque reserve from converter
 *
 *                   Conv_nTrbnMod    : modelled turbine speed
 *                   Conv_nTrbnOld    : old turbine speed
 *                   Conv_trqLdFlt    : filtered torque load
 *                   Conv_trqLdMod    : torque load calculation modelled
 *
 *
 *
 * Remarks     :
 *
 * Exceptions  :
 *
 *
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__pt__NormalSpeed__START
void Conv_LdCalc_Proc(void)
{
__PRAGMA_USE__pt__10ms__RAM__s32__START
    static SrvX_DebounceState_t stLvrPosRDDeb;  /* Debounce state structure */
__PRAGMA_USE__pt__10ms__RAM__s32__END

    #if(TRQCONVLDMOD_SY > 0)
__PRAGMA_USE__pt__10ms__RAM__s32__START
       static SrvX_DebounceState_t stLvrOffDeb;    /* Debounce state structure */
__PRAGMA_USE__pt__10ms__RAM__s32__END
    #endif

__PRAGMA_USE__pt__10ms__RAM__s32__START
    static SrvX_DebounceState_t stLvrPosOffDeb; /* Debounce state structure */
    static SrvX_DebounceState_t stTrqResvDeb;   /* Debounce state structure */
__PRAGMA_USE__pt__10ms__RAM__s32__END

__PRAGMA_USE__pt__10ms__RAM__x8__START
    static uint8  bLvrPosRD;                    /* flag whether lever is active or not */

    static uint8  bprevLvrPosRD;                /* static variable edge dectection */
    static uint8  bprevLvrPosRDFal_1;           /* static variable edge dectection */
    static uint8  bprevLvrPosRDFal_2;           /* static variable edge dectection */
__PRAGMA_USE__pt__10ms__RAM__x8__END

    SrvX_DebounceParam_t LvrPosRDDebParStr;  /* Debounce parameter structure */
    SrvX_SearchRes_t dsttOilX;      /* search result of X axis distribution */
    sint16 tmpcalc_s16;            /* local variables for intermediate calculation */
    sint16 trqLd;                  /* local variables for sendreceive message updation */

    #if(TRQCONVLDMOD_SY > 0)
       sint16 facVel;                 /* local variables for intermediate calculation */
       sint32 trqStatSqBuftemp_s32;   /* temp buffer for square of stationary speed   */
       sint16 nSetPLo;                /* temp buffer from array SpdGov_nSetPLo from Modul spdgov_trqcalc_pacoin.xml */
       sint32 nstatSq_s32;            /* local variable for intermediate calculation  */
       uint8  bTrqLdLvrOffBuff_u8;    /* flag for gear state to build torque load     */
       sint16 rNTrbnNStat;            /* ratio of turbine speed and stationary speed  */
    #endif

    sint32 tiUpRglPT1;
    sint32 tiDwnRglPT1;
    sint32 tiTrqResvPT1;
    sint16 tiTmpUpRglPT1;
    sint16 tiTmpDwnRglPT1;
    sint16 tiTmpTrqResvPT1;
    sint16 trqLdResvFlt_s16;       /* buffer for filtered */
    sint16 nTrbnExp_s16;           /* expected turbine speed  */
    sint16 trqLdMaxLim_s16;        /* limitation for torque load from CAN */
    sint16 trqLdTrqResvTotBuf_s16; /* torque load buffer for sum of torque load and reserve */
    sint16 trqLdFltRslt_s16;       /* torque load filtered to build torque reserve */
    sint16 trqLdDiff_s16;          /* buffer for torque load difference */
    sint16 trqResvHiInc_s16;       /* torque reserve for high increment */
    sint16 trqResvAdd_s16;         /* additional torque reserve for engaged lever */
    sint16 trqLdBefLim_s16;        /* torque load before torque limitation */
    sint16 rTraGearFlt_s16;        /* transmission gear ratio filtered */
    sint16 nTrbnDiff_s16;          /* turbine speed difference */
    sint16 trqLdOfs_s16;           /* torque load offset */
    sint16 trqStatSqBuf_s16;       /* buffer for square of stationary speed */
    sint16 trqPmpBuf_s16;          /* torque pump */
    sint16 trqLosDfftl_s16;        /* Differential torque-losses */
    sint16 trqLdCan_s16;           /* buffer for torque load CAN*/
    sint16 nTrbnCorrVal_s16;       /* value for correction of turbine speed */
    sint16 facDepNTrbnNStat_s16;   /* factor for turbine speed stationary speed */
    sint16 trqLdPreFlt;            /* Local variable for message*/
    sint16 trqOilCoolrPmp;            /* Local Variable for troque correction factor for Oil pump cooler*/
    uint8 bCalcActv_u8;            /* flag for calculation active */
    uint8 bLvrPosRDBuf_u8;         /* flag for lever state */
    uint8 bTrqLdCanPtd_u8;         /* flag for torque load via CAN permitted */
    uint8 btmp_u8;                 /* local variables for intermediate calculation */
    uint8 btmpDeb;                 /* local variables for intermediate calculation */
    uint8 bLvrPosEdgeRis;          /* flag to hold status of edge detected*/
    uint8 bLvrPosRDEdgeFal;        /* flag to hold status of edge detected*/
    uint8 bCvtTrans_u8;            /* local variable for intermediate calculation */
    uint8 stTmp_u8 ;               /* local variable for intermediate calculation */
    

    nTrbnCorrVal_s16 =0;           /*Local variable initialized */
    facDepNTrbnNStat_s16 =0;       /*Local variable initialized */
    trqPmpBuf_s16 =0;              /*Local variable initialized */
    trqStatSqBuf_s16=0;            /*Local variable initialized */
    trqLdCan_s16 =0;               /*Local variable initialized */
    nTrbnDiff_s16 = 0;             /*Local variable initialized */
    trqLosDfftl_s16 = 0;           /*Local variable initialized */
    trqOilCoolrPmp = 0;


    if(Conv_bConvActv != FALSE)
    {
        /*SendReceive message updated to a local variable  */
        trqLd = Conv_trqLd;

        /* message updated to a local variable  */
        trqLdPreFlt=Conv_trqLdPreFlt;


        bLvrPosRD = (!PT_bNoGrip);

        Conv_bLvrPosRD_mp = bLvrPosRD;

       if (DSM_GetDscPermission(FId_ConvLdCalcLvrPos) && (Gbx_stGearLvr == Conv_numLvrPosRevGear_C) )
           {
               /* flag for reverse lever state updated  */
               Conv_bRevLvrPos = TRUE;
           }
       else
           {
            if((!bLvrPosDebRD != FALSE)||(bLvrPosRD != FALSE))
              {
                /* flag for reverse lever state updated  */
                Conv_bRevLvrPos = FALSE;

              }
           }

        if(Conv_bRevLvrPos != FALSE)
        {
            /* Debounce parameter set according to the flag for reverse lever state */
            SrvX_DebounceSetparam( &LvrPosRDDebParStr, Conv_tiTempDepRevLvrDebNeg,
                Conv_tiTempDepRevLvrDebPos);
        }
        else
        {
            /* Debounce parameter set according to the flag for reverse lever state */
            SrvX_DebounceSetparam(&LvrPosRDDebParStr, Conv_tiTempDepLvrDebNeg,
                Conv_tiTempDepLvrDebPos);
        }

        /* Debouncing the flag whether lever is active or not*/
        bLvrPosDebRD = SrvX_Debounce( bLvrPosRD , &stLvrPosRDDeb, &LvrPosRDDebParStr, DT);

        Conv_bLvrPosDebRD_mp = bLvrPosDebRD;


        /* flag for calculation active updated */
        bCalcActv_u8 = (!Conv_bTrqLdCan) && ((bLvrPosRD)||(bLvrPosDebRD));

        /* flag for calculation active measuring point */
        Conv_bCalcActv_mp =  bCalcActv_u8;

        if(bCalcActv_u8 != FALSE)
        {
            /* local variables */
            sint32 temp32_1;
            sint32 temp32_2;
            sint16 temp16_1;
            sint16 temp16_2;
            sint32 kmh2mmin;
            sint32 shiftright7;
            sint32 zwanzig;


            kmh2mmin    = 2133; /* factor for conversion km/h -> m/min = 1000/60 = 16.66 << 7 =
            2133 */
            shiftright7 = 128;  /* 2133 >> 7 = 16.66 */
            zwanzig     = 20;   /* correction factor */


            /* conversion km/h -> m/min */
            temp32_1 = SrvB_Mul32((sint32)GlbDa_vXFlt, kmh2mmin);

            /* m/min -> 1/min (transaxle speed) */
            temp32_2 = SrvB_MulDiv32(temp32_1, zwanzig, (sint32)GlbDa_lWhlCirc);

            /* shift right */
            temp16_1 = SrvB_Div16(temp32_2, shiftright7);

            /* 1/min (transaxle speed) -> 1/min (gearbox ountput)*/
            temp16_2 = SrvB_MulDiv16((sint32)temp16_1, VehMot_rTrqDfftl, TRANS_R_RES_REV);

            /* transmission gear ratio filtered */
            rTraGearFlt_s16 = SrvX_PT1S16(PT_rTraGear, &rTraGearPT1, Conv_tiRTraGearPT1_C, DT);

            /* 1/min (gearbox ountput speed) -> 1/min (turbine speed)*/
            Conv_nTrbnMod = SrvB_MulDiv16((sint32)temp16_2, rTraGearFlt_s16, TRANS_R_RES_REV);

        }

        if(Conv_bTrbnSpdCan && (DSM_GetDscPermission(FId_ConvLdNTrbnCan)))
        {
            /* turbine speed updated */
            Conv_nTrbn = Gbx_nTrbn;
        }
        else
        {
            /* turbine speed updated */
            Conv_nTrbn = Conv_nTrbnMod;
        }

        /* turbine speed difference */
        nTrbnDiff_s16 =  SrvB_Sub16(Conv_nTrbn,Conv_nTrbnOld);

        /* old turbine speed stored */
        Conv_nTrbnOld  = Conv_nTrbn ;

        if( nTrbnDiff_s16<Conv_nTrbnLoLim_C )
        {
            /* value for correction of turbine speed */
            nTrbnCorrVal_s16 =  SrvB_MulDiv16( nTrbnDiff_s16, Conv_facNTrbnCorr_C, FACT_RES_REV);
        }
        else
        {
            /* value for correction of turbine speed */
            nTrbnCorrVal_s16 = Conv_nTrbnMinCorrVal_C;
        }
        /* expected turbine speed*/
        nTrbnExp_s16 = SrvB_Add16(Conv_nTrbn, nTrbnCorrVal_s16);

        /*turbine speed difference measuring point*/
        Conv_nTrbnDiff_mp = nTrbnDiff_s16;

        /* value for correction of turbine speed measuring point */
        Conv_nTrbnCorrVal_mp = nTrbnCorrVal_s16;

        /* expected turbine speed measuring point */
        Conv_nTrbnExp_mp = nTrbnExp_s16;

        if(Conv_bRevLvrPos != FALSE)
        {
            /* torque load offset updated */
            trqLdOfs_s16= Conv_trqLdRevLvrPos;
        }
        else
        {
            /* torque load offset updated */
            trqLdOfs_s16= Conv_trqLdLvrPosNeutr;
        }
    /* calculation of load offset torque for Oil cooler Pump Active */
    #if (CONV_LDOILCOOLRPMP_SY > 0)

        if(Conv_swtOilCoolrOfsSel_C != FALSE)
        {
            if((DSM_GetDscPermission(FId_ConvLdOilCoolrPmp)) != FALSE)
                {
                    /* Calculation of correction factor torque based on the Oil cooler pump toruqe*/
                    trqOilCoolrPmp = SrvB_MulDiv16(Conv_trqOilCoolrPmp, Gbx_ratOilCoolrPmp,
                                                    SrvB_Mul16(PRC_RES_REV,100));

                    /* Addtion of Load offset torque with the Correction Torue */
                    trqLdOfs_s16 = SrvB_Add16(trqOilCoolrPmp,trqLdOfs_s16);

                }
            else
                {
                    /* Addtion of Load offset torque with the Correction Replacement Torue */
                    trqLdOfs_s16 = SrvB_Add16(Conv_trqOilCoolrPmpRepl,trqLdOfs_s16);
                }

        }
        else
        {

        }
            
    #endif
        /* torque load offset measuring point */
        Conv_trqLdOfs_mp = trqLdOfs_s16;

       #if(TRQCONVLDMOD_SY > 0)
            /* input to the debounce function */
            btmpDeb  =(uint8 )( (bLvrPosRD) && (Tra_numGear == GEAR0 ));

            stTmp_u8 =  SrvX_Debounce(btmpDeb, &stLvrOffDeb, &Conv_LvrOffDebP, DT);

            btmp_u8 = ( Conv_bGearOff && stTmp_u8 );



                if(bCalcActv_u8 != FALSE)
                {
                    sint16 temp1_s16;

                    nSetPLo = SpdGov_nSetPLo[SPDGOV_NSETP_ARRAY_HLSDEM_POS];
                    nstatSq_s32 =  SrvB_Mul32((sint32)nSetPLo,(sint32)nSetPLo);

                    /* buffer for square of stationary speed updated */
                    trqStatSqBuftemp_s32 = SrvB_MulDiv32((sint32)Conv_facOilTempDepTrqPmp, nstatSq_s32,
                    NORM_TRQTONSQR );
                    if (trqStatSqBuftemp_s32 > MAXSINT16)
                    {
                        trqStatSqBuf_s16 = MAXSINT16;
                    }
                    else if(trqStatSqBuftemp_s32 < MINSINT16)
                    {
                        trqStatSqBuf_s16 = MINSINT16;
                    }
                    else
                    {
                        trqStatSqBuf_s16 = (sint16)trqStatSqBuftemp_s32;
                    }

                    /* flag for gear state to build torque load updated */
                    bTrqLdLvrOffBuff_u8 = btmp_u8 ;


                    if (Conv_stCalcNTrbnNStat_C == 0)
                    {
                        /* ratio of turbine speed and stationary speed */
                        rNTrbnNStat=SrvB_MulDiv16(nTrbnExp_s16, TRANS_R_RES_REV , nSetPLo );
                    }
                    else if (Conv_stCalcNTrbnNStat_C == 1)
                    {
                        /* ratio of turbine speed and engine speed */
                        rNTrbnNStat=SrvB_MulDiv16(nTrbnExp_s16, TRANS_R_RES_REV , Epm_nEng );
                    }
                    else if (Conv_stCalcNTrbnNStat_C == 2)
                    {
                        /* ratio of turbine speed and MAX(stationary speed, engine speed) */
                        rNTrbnNStat=SrvB_MulDiv16(nTrbnExp_s16, TRANS_R_RES_REV , SrvB_Max_S16(nSetPLo, Epm_nEng) );
                    }
                    else
                    {
                        /* ratio of turbine speed and MAX(stationary speed, idle reference speed) */
                        rNTrbnNStat=SrvB_MulDiv16(nTrbnExp_s16, TRANS_R_RES_REV , HLSDem_nSetPTrckCpy);
                    }

                    /* measurement point */
                    Conv_rNTrbnNStat_mp = rNTrbnNStat;

                    /* factor dependent on turbine and stationary speed */
                    tmpcalc_s16 = SrvX_IpoCurveS16(rNTrbnNStat, Conv_facDepNTrbnNStat_CUR);

                    /* Hierarchy turbine speed */
                    if( (!Conv_bTrbnSpdCan ) && (!(DSM_GetDscPermission(FId_ConvLdVel))) )
                    {
                    facVel = Conv_facVelErr_C;
                    }
                    else
                    {
                    facVel = Conv_facVelNoErr_C;
                    }
                    /* factor for turbine speed stationary speed */
                    facDepNTrbnNStat_s16 = SrvB_MulDiv16(tmpcalc_s16 ,facVel,FACT_RES_REV);

                    if(bTrqLdLvrOffBuff_u8 != FALSE)
                    {
                    /* torque pump buffer updated */
                    trqPmpBuf_s16 = SrvB_MulDiv16(Conv_trqStatSqLvrPosNeutr_C ,facDepNTrbnNStat_s16,
                        FACT_RES_REV);
                    }
                    else
                    {
                    /* torque pump buffer updated */
                    trqPmpBuf_s16 = SrvB_MulDiv16(trqStatSqBuf_s16 ,facDepNTrbnNStat_s16,FACT_RES_REV);
                    }

                    /* Differential torque-losses updated */
                    trqLosDfftl_s16 = SrvB_MulDiv16((sint32)Conv_trqLosDfftl,(sint32)FACT100_RES_REV,(sint32)PT_rTrq);

                    /* addition of torque pump buffer and  torque load offset */
                    temp1_s16 = SrvB_Add16(trqPmpBuf_s16, trqLdOfs_s16);

                    /* torque load calculation modelled updated */
                    Conv_trqLdMod = SrvB_Add16((sint32)temp1_s16, (sint32)trqLosDfftl_s16);
                }
            /* buffer for torque measuring point */
              Conv_trqStatSqBuf_mp = trqStatSqBuf_s16;

              /* factor for turbine speed stationary speed measuring point */
              Conv_facDepNTrbnNStat_mp = facDepNTrbnNStat_s16;

              /* torque pump measuring point */
              Conv_trqPmpBuf_mp =  trqPmpBuf_s16;

              /* Differential torque-losses measuring point */
              Conv_trqLosDfftl_mp = trqLosDfftl_s16;
        #endif

        /* flag for torque load via CAN permitted */
        bTrqLdCanPtd_u8 = DSM_GetDscPermission(FId_ConvLdTrqLdCan);

        /* limitation for torque load from CAN calculated */
        trqLdMaxLim_s16 =SrvX_IpoMapS16S16( GlbDa_vXFlt , TS_tClntEngOut, Conv_trqLdMaxLim_MAP);

        /* limitation for torque load from CAN measuring point  */
        Conv_trqLdMaxLim_mp = trqLdMaxLim_s16 ;

        if(bTrqLdCanPtd_u8 != FALSE)
        {
            /* buffer for torque load CAN updated */
            trqLdCan_s16  =SrvB_Min_S16(trqLdMaxLim_s16,(sint16)Gbx_trqConvLos);
        }
        else
        {
            /* buffer for torque load CAN updated */
            trqLdCan_s16  =SrvB_Min_S16(trqLdMaxLim_s16,Conv_trqLdReplCan_C);
        }

        #if(TRQCONVLDMOD_SY > 0)
            if(Conv_bTrqLdCan != FALSE)
            {
                /* prefiltered torque load updated */
                trqLdPreFlt = trqLdCan_s16;
            }
            else if(bLvrPosDebRD != FALSE)
            {
                /* prefiltered torque load updated */
                trqLdPreFlt = Conv_trqLdMod ;
            }
            else
            {
                /* prefiltered torque load updated */
                trqLdPreFlt = trqLdOfs_s16;
            }
        #else
            if(Conv_bTrqLdCan != FALSE)
            {
                /* prefiltered torque load updated */
                trqLdPreFlt = trqLdCan_s16;
            }
            else
            {
                /* prefiltered torque load updated */
                trqLdPreFlt = trqLdOfs_s16;
            }
        #endif

        /* flag for building torque reserve updated*/
        Conv_bTrqResv=( (!bLvrPosDebRD)  && (bLvrPosRD) ) ;

        dsttOilX = (SrvX_SearchRes_t)SrvX_DistrSearchS16((sint32)Conv_tOil,
                                                         (sint32)Conv_tOil_DST[0],
                                                         &Conv_tOil_DST[1]);

        tiTmpUpRglPT1  = SrvX_IpoGroupCurveS16(dsttOilX, Conv_tiUpRglPT1_GCUR);
        tiTmpDwnRglPT1 = SrvX_IpoGroupCurveS16(dsttOilX, Conv_tiDwnRglPT1_GCUR);
        tiUpRglPT1 = SrvB_Div32(CONV_T1_16_TO_1_T1_32, tiTmpUpRglPT1);
        tiDwnRglPT1 = SrvB_Div32(CONV_T1_16_TO_1_T1_32, tiTmpDwnRglPT1);

        if( (!Conv_bTrqResv) || (Conv_bTrqLdFlt) )
        {
            if(trqLd<trqLdPreFlt)
            {
                /* filtered torque load  */
                Conv_trqLdFlt = SrvX_PT1S16(trqLdPreFlt, &trqLdPT1 , tiUpRglPT1 , DT);
            }
            else
            {
                /* filtered torque load  */
                Conv_trqLdFlt = SrvX_PT1S16(trqLdPreFlt, &trqLdPT1 , tiDwnRglPT1 , DT);
            }
        }

        /*Raising edge detection */

        if(bLvrPosRD && (!bprevLvrPosRD))
        {
            bLvrPosEdgeRis = TRUE;
        }
        else
        {
            bLvrPosEdgeRis = FALSE;
        }
        /* updating previous value for next cycle*/
        bprevLvrPosRD = bLvrPosRD;


        /* Falling edge detection */
        if((!bLvrPosRD) && (bprevLvrPosRDFal_1))
        {
            bLvrPosRDEdgeFal = TRUE;
        }
        else
        {
            bLvrPosRDEdgeFal = FALSE;
        }
        /* updating previous value for next cycle*/
        bprevLvrPosRDFal_1 = bLvrPosRD;

        /* flag for lever state */
        bLvrPosRDBuf_u8 = ( (bLvrPosRDEdgeFal) && (Conv_bTrqResvLvrOff) );


        /* Falling edge detection */

        stTmp_u8 = (VehMot_stBrkPed == BRKPED_ACTV) ;

        if((!stTmp_u8) && (bprevLvrPosRDFal_2))
        {
            bLvrPosRDEdgeFal = TRUE;
        }
        else
        {
            bLvrPosRDEdgeFal = FALSE;
        }
        /* updating previous value for next cycle*/
        bprevLvrPosRDFal_2 = stTmp_u8;


        btmp_u8 =( (bLvrPosRDEdgeFal) && (PT_bConvSlipOpn) );

        if(PT_stTraType == TRA_CVT)
        {
            bCvtTrans_u8  = ((bLvrPosRDBuf_u8) || (Conv_bTrqResvBrkEnd && btmp_u8)) ;

        }
        else
        {
            bCvtTrans_u8 = bLvrPosRDBuf_u8 ;
        }

        /* Debouncing the flag bCvtTrans_u8 */
        btmpDeb =SrvX_Debounce(bCvtTrans_u8, &stLvrPosOffDeb, &Conv_LvrPosOffDebP, DT) ;

        tiTmpTrqResvPT1  = SrvX_IpoGroupCurveS16(dsttOilX, Conv_tiTrqResvPT1_GCUR);
        tiTrqResvPT1 = SrvB_Div32(CONV_T1_16_TO_1_T1_32, tiTmpTrqResvPT1);

        if( btmpDeb || bLvrPosEdgeRis || Conv_bTrqResv )
        {
            /* Setting state for PT1 Filter */
            SrvX_PT1SetState(&trqResvAddPT1,Conv_trqResvTempDep);
            trqLdResvFlt_s16 = Conv_trqResvTempDep;
        }
        else
        {
            /* buffer for filtered additional torque reserve updated  */
            trqLdResvFlt_s16 = SrvX_PT1S16(Conv_trqResvPreFlt_C, &trqResvAddPT1,
                                             tiTrqResvPT1,DT);
        }

        /* buffer for filtered additional torque reserve measuring point */
        Conv_trqLdResvFlt_mp = trqLdResvFlt_s16;

        /* not of flag for torque load via CAN permitted debounced */
        btmpDeb =SrvX_Debounce((!bTrqLdCanPtd_u8), &stTrqResvDeb, &Conv_TrqResvDebP, DT) ;

        if(btmpDeb != FALSE)
        {
            /* Setting state for PT1 Filter */
            SrvX_PT1SetState(&trqResvPT1, trqLdPreFlt);

        }
        /* torque load filtered to build torque reserve */
        trqLdFltRslt_s16 = SrvX_PT1S16(trqLdPreFlt, &trqResvPT1,Conv_tiTrqLdPT1_C, DT);

        /* torque load filtered to build torque reserve measuring point */
        Conv_trqLdFltRslt_mp= trqLdFltRslt_s16 ;

        /* buffer for torque load difference updated */
        trqLdDiff_s16 =SrvB_Sub16(trqLdPreFlt,trqLdFltRslt_s16) ;

        /* measuring point for torque load difference */
        Conv_trqLdDiff_mp = trqLdDiff_s16 ;

        tmpcalc_s16 = SrvB_MulDiv16(trqLdDiff_s16 ,Conv_facGnTrqHiInc_C, FACT1_RES_REV   );

        /* torque reserve for high increment updated */
        trqResvHiInc_s16 = SrvB_Sub16(tmpcalc_s16,Conv_trqLdGnFacHysDec_C) ;

        /* measuring point torque reserve for high increment updated */
        Conv_trqResvHiInc_mp = trqResvHiInc_s16;

        tmpcalc_s16 = SrvB_Max_S16(trqResvHiInc_s16,Conv_trqResvMinLim_C);

        /* additional torque reserve for engaged lever */
        trqResvAdd_s16 = SrvB_Add16(tmpcalc_s16,trqLdResvFlt_s16);

        /* measuring point additional torque reserve for engaged lever */
        Conv_trqLdResvAdd_mp = trqResvAdd_s16;


        tmpcalc_s16 = SrvB_MulDiv16(trqResvAdd_s16 ,Conv_facGnTrqResv_C, FACT_RES_REV);

        if(bLvrPosDebRD != FALSE)
        {
            /* torque load before torque limitation updated */
            trqLdBefLim_s16 = SrvB_Add16(Conv_trqLdFlt,tmpcalc_s16);
        }
        else
        {
            /* torque load before torque limitation updated */
            trqLdBefLim_s16 = SrvB_Add16(Conv_trqLdFlt,Conv_trqResvNeutrLvrPos_C);
        }

        /* measuring point for torque load before torque limitation updated */
        Conv_trqLdBefLim_mp = trqLdBefLim_s16;
        #if(TRQCONVLDMOD_SY > 0)
            if(Conv_bTrqLdCan != FALSE)
            {
                /* torque load buffer for sum of torque load and reserve updated */
                trqLdTrqResvTotBuf_s16 = SrvB_Add16(trqResvAdd_s16,trqLdCan_s16);
            }
            else if(bLvrPosRD != FALSE)
            {
                /* torque load buffer for sum of torque load and reserve updated */
                trqLdTrqResvTotBuf_s16 = SrvB_Add16(trqResvAdd_s16,Conv_trqLdMod);
            }
            else
            {
                /* torque load buffer for sum of torque load and reserve updated */
                trqLdTrqResvTotBuf_s16 =  SrvB_Add16(trqResvAdd_s16,Conv_trqResvRepl_C);
            }
        #else
            if(Conv_bTrqLdCan != FALSE)
            {
                /* torque load buffer for sum of torque load and reserve updated */
                trqLdTrqResvTotBuf_s16 = SrvB_Add16(trqResvAdd_s16,trqLdCan_s16);
            }
            else
            {
                /* torque load buffer for sum of torque load and reserve updated */
                trqLdTrqResvTotBuf_s16 = SrvB_Add16(trqResvAdd_s16,Conv_trqResvRepl_C);
            }
        #endif

        /* measuring point for torque load buffer for sum of torque load and reserve  */
        Conv_trqLdTrqResvTotBuf_mp = trqLdTrqResvTotBuf_s16;

        /* torque load from converter updated to local variable*/
        trqLd = SrvB_Min_S16(trqLdBefLim_s16,(sint16)Conv_trqLdTempDepLim);

        tmpcalc_s16 = SrvB_Sub16(trqLdTrqResvTotBuf_s16,trqLd);

        if (Conv_bCalc != FALSE)
        {
            /* torque reserve from converter updated */
            Conv_trqResv = SrvB_Max_S16(tmpcalc_s16,Conv_trqResvLoLim_C);
            /*SendReceive message updated*/
            Conv_trqLd = trqLd;
        }
        else
        {
            Conv_trqLd = TRQ_ZERO;
            Conv_trqResv = TRQ_ZERO;
        }

        /* message updated */
        Conv_trqLdPreFlt = trqLdPreFlt;

    }

}
__PRAGMA_USE__CODE__pt__NormalSpeed__END
