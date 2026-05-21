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

#ifndef _ACCPED_DRVDEMDES_INL_H
#define _ACCPED_DRVDEMDES_INL_H

/**
 *********************************************************************
 * \moduledescription
 *    header file for inline definition of AccPed_DrvDemDes
 *
 *********************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
 #if(COVMD_INHOUSE_SC == 0)

#include "clth.h"
#include "dsm.h"
#include "accped_lib.h"
#include "srvb.h"
#include "srvx.h"
#endif

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

__PRAGMA_USE__vehmot__10ms__RAM__x32__START
/* Struct containing Old value of Torque Factor - Desired Path Old Switch Value of                */
/* Torque Transition Switch - Desired Path Intern stored value of Accel Pedal Demand - Des Path   */

#if(COVMD_INHOUSE_SC == 0)
static TrqSwtState TrqDesSwt;
#if (SPRTEXTD_SY > 0 && VEHM_TQTRANENA_SC == 0)
static sint32 IntState_facIpoSprt;
#endif
static SrvX_RampParam_t AccPed_dtrqStrt;
/* PT1 state for V/n ratio, if the calculation of the desired pull torque is gear dependend       */
static sint32      PT1StateRVnTrqEngVn;
static sint32      AccPed_DrvDemDes_RampState;

#if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL)
static SrvX_RampParam_t AccPed_dtqDORmpStruct;
static sint32 tqDOInrDes;
static uint8 flgDOCor;
#endif

#if (WNTR_SY == 1 && VEHM_TQTRANENA_SC == 0)
static sint32      RampState_rAPP;      /* Ramp State Variable - AccPed_rAPP                      */
#endif
#if (VEHM_TQTRANENA_SC > 0)
uint8 stSwitchOffCond;
uint8 nrDrvModActv;
uint8 RSFF_reset;
uint8 RSFF_set;
sint16 trqModTgt;
sint16 Sub_newoldtrq;
sint32 Ramp_stdivcheck;
sint32 Div_facrmpslop;
sint32 facrmpslop_pos;
sint32 facrmpslop_neg;
sint32 facComp;
static uint8  nrDRvModActvOld;
static uint8 RSFF_State;
static sint16 trqTgtOut;
static sint16  trqModTgtOld;
static sint16 AccPed_DrvDemDes_FacRampDir;
static sint32 facModTrq;
static sint32 facModTrq_stat;
static SrvX_RampParam_t AccPed_FacRmp;
bool RSFF_Out;
bool stRampEnd;
static bool Rmptgtrchd;

#endif

#endif
__PRAGMA_USE__vehmot__10ms__RAM__x32__END

__PRAGMA_USE__vehmot__10ms__RAM__x16__START
/* Stores the output of the Torque Transition Switch for the desired path                         */
#if(COVMD_INHOUSE_SC == 0)
static sint16      trqDesOut;
static sint16      trqDesEngCnv;
static sint16      AccPed_DrvDemDes_RampDir;

static sint16      trqDesTransFreeze;  /* Freezed Output to Torque Transition Function (Desired)  */
static sint16      rVnTrqEngActvOld;   /* Old value of v/n ratio                                  */
#endif
__PRAGMA_USE__vehmot__10ms__RAM__x16__END

__PRAGMA_USE__vehmot__10ms__RAM__x8__START
#if(COVMD_INHOUSE_SC == 0)
#if (WNTR_SY == 1 && VEHM_TQTRANENA_SC == 0)
static uint8       RampFlag_rAPP;       /* flag for old switch pos. and ramp activation state     */
#endif

static bool        numTrqActOld;       /* Old Value of Driving Behaviour Number                   */
static bool        swtrVnFreeze;       /* Switch to enable freezing of the current v/n ratio      */
static bool        stLstConvCD;        /* Last state of clutch switch (ConverterComp.Driver)      */
static bool        stStrtActv;         /* Indicates that a start is happening                     */
#endif
__PRAGMA_USE__vehmot__10ms__RAM__x8__END

#if(COVMD_INHOUSE_SC == 0)
static byte_access MapSel;             /* Map selection for Grouped Maps                          */
                                       /* Input Structs for Torque Transition Function            */

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */
LOCAL_INLINE void AccPed_DrvDemDes_Init_inl(void);
LOCAL_INLINE sint16 AccPed_DrvDemDes_PullConventional_inl(sint16 ratioAPP);

#if(ACCPED_OVRRUNRMP_SY == 1)
LOCAL_INLINE sint32 AccPed_DrvDemDes_OvrRunCurve_inl(sint16 ratioAPP, sint32 DragTorque,
                       sint32 trqDesCompWhl);
#endif

#if(MSTSHFT_SY == 1)
LOCAL_INLINE sint32 AccPed_DrvDemDes_PullMastershift_inl(sint16 ratioAPP);
  
#endif

#if(MSTSHFT_SY == 1)
LOCAL_INLINE sint32 AccPed_DrvDemDes_SwitchMSConv_inl(sint32 trqConventional, sint32 trqMS);
                       
#endif
#endif
/*
 ***************************************************************************************************
 * Variant Receive messages:    PT_stTraRevGear
 * Variant Send messages:       none
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Inline function PullConventional
 ***************************************************************************************************
*/

__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
LOCAL_INLINE void AccPed_DrvDemDes_Init_inl(void)
{
  #if(COVMD_INHOUSE_SC == 0)
    /* Initial value of Freeze Switch for v/n ratio is set to FALSE */
    swtrVnFreeze = FALSE;

    /* Initial Value of v/n Ratio is set to ZERO */
    rVnTrqEngActvOld = V2N_ZERO;

    /* Get initial state of clutch switch */
    stLstConvCD = SrvB_GetBit(Clth_st, CLTH_ST_OPN_BP);

    /* Assign initial value of Factor for Torque Transition as 1 for Desired Path */
    TrqDesSwt.facTrq = FACTLOW_ONE;

    /* Assign initial value of Acc. Ratio for Torque Transition for Desired Path */
    /* Use ALWAYS the filtered Value of APP for "DS & GS" */
    TrqDesSwt.rDemVal = APP_r;

    /* Initial value of torque during starting phase */
    trqDesEngCnv = 0;
    stStrtActv = FALSE;

    /* Assign initial value of Active Driving Behaviour */
#if(MSTSHFT_SY == 1)
    if(AccPed_stMS == CODT_SWTCOTYPE_MSFT)
    {
        numTrqActOld = ACCPED_TRQACT_ATMSNORMAL;
    }
    else
    {
        numTrqActOld = ACCPED_TRQACT_ATCONORMAL;
    }
#else
    numTrqActOld = ACCPED_TRQACT_ATCONORMAL;
#endif

#if(SPRTEXTD_SY > 0 && VEHM_TQTRANENA_SC == 0)
    SrvX_IntSetState(&IntState_facIpoSprt, FACTLOW_ONE);
#endif
#endif
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END

__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
#if(COVMD_INHOUSE_SC == 0)
LOCAL_INLINE sint16 AccPed_DrvDemDes_PullConventional_inl(sint16 ratioAPP)
{
/**
 ***************************************************************************************************
 *     The inline function calculates the driver demand torque, and places the demand in terms of
 * inner engine torque as the return value. This value is multiplied in the ".c" file to convert
 * the demand to propulsion torque. The multiplication factor is :
 * AccPed_rTrq = (Power train Trq ratio and Differential Trq ratio )
 * ( this is basically the trq amplification factors provided by the Gearbox and the Differential )
 *
 *     The Driver demand Trq calculatios are parallely calculated over two different paths :
 *         * Lead path with consideration of Unfiltered Acceleration pedal position value
 *         * Desired path with consideration of Filtered Acceleration pedal position value
 *     The need for this division arrives because, the Desired path ultimately determines the
 * fuel setpoint, which influences the Power generated by engine. Here a filtered value of Accped
 * position is considered to avoid drastic power jumps for rapid variations in driver demand The
 * filtering in the entire setpoint path is important to maintain smooth driveabality.
 *     Whereas for drastic driver demands the AirSystem should be ready to provide enough air
 * supply for combustion correspoding to setpoint. But since airsystem also involves lot of
 * Actuators which are operated with a smooth filtering effect. Hence to predict the drastic
 * demand changes in advance and to be prepared for supporting the hike in setpoint, the
 * lead path considers the  unfilterd Accped position.
 *     The actual delay betwwe the two paths occurs only during Drastic changes in Driver Demand
 * and the delay factor is very less (in 100s of millisecs). A typical comparision looks like:
 *
 *                                                --------------------
 *                                              '<----->'
 *                                            '      '
 *                                           '    '
 *                    Lead Path Demand --> '   '
 *                                        '  '<-- Desired Path demand
 *                      ----------------'--'
 *
 *                                        <-----> indicates the delay
 *
 *     In this inline the Desired response is calculted, whereas the other inline
 * (accped_drvdemlead_inl.h)calculates the demand for the Lead path. The same sets of Trq Demand
 * selection maps are used in both the Paths except the Accped Position value (flt or unflt) varies!
 *
 ***************************************************************************************************
 *$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
 *                                          ----------------------
 *                                         |^^^^^^^^^^^^^^^^^^^^^^^|
 *                                         |^^^^^^^^CARISMA^^^^^^^^|Carisma factor
 *                                         |^^^^^^^^^^^^^^^^^^^^^^^|--------
 *                                         |^^^^^^^^^^^____________|        |
 *                                         |^^^^^^^^^^|SPRT_SY = 1 |        |
 *                                          -----------------------         |
 *                                                                          |
 *                                                                          |
 *                                                                          |
 *  ----------------------                  -----------------------         |
 * |~~~~~~~~~~~~~~~~~~~~~~~|               |                       |        |
 * |~~~WINTERFAHRPROGRAM~~~| reevaluated   |       NORMAL          |        |         PullEngTrq
 * |~~~~~~~~~~~~~~~~~~~~~~~|==============>|    PULL BEHAVIOUR     |======>(*)====>(+)==========>
 * |~~~~~~~~~~~____________| APP ratio     |                       |                |
 * |~~~~~~~~~~|WNTR_SY = 1 |               |                       |                |
 *  -----------------------                 -----------------------                 |
 *                                                                                  |
 *                                                                                  |
 *                                                                                  |
 *                                                   -------------------------------|
 *                                                   DriveOff Governor trq
 *
 *                                           ~~~~
 *                                           ~~~~ => optional block (active if WNTR_SY=1)
 *                                           ~~~~
 *
 *                                           ^^^^
 *                                           ^^^^ => optional block (active if SPRT_SY=1)
 *                                           ^^^^
 *
 *
 *     Apart from the normal Pull behaviour in AccPed, there are two other optional blocks,
 * "WINTERFAHRPROGRAM" & "CARISMA", which could be activated by "WNTR_SY" & "SPRT_SY" respectively.
 *     Note that at any point of time, in a system only one of them would be active.
 *
 *
 * WINTERFAHRPROGRAM:     This functional block reevaluates the APP ratio signal, in case the driver
 * '''''''''''''''''  chooses the winter drive mode, by receiving the information from DE. At the
 *                    moment the sofware can handle 2 winter modes WNTR1 & WNTR2, with dedicated
 *                    reevaluation maps for each mode. The number of active modes is determined by
 *                    "DRVPRGSWT_NNUMWNTR". the new ratio is available as AccPed_rAPP.
 *
 *
 * CARISMA:     This functional block provides an extra multiplication factor, for the pull
 * ''''''' behaviour torque. The factor can amplify or deamplify the pull demand depending on
 *         whether the active mode is SPRT or WNTR. At the moment the software can handle 3 SPRT
 *         modes and 2 WNTR modes. Each driving program mode has a dedicated map for factor
 *         evaluation. Note that Carisma can itself support WNTR mode, this is the reason why both
 *         the functional blocks should never be active simultaneously.
 *
 *    To optimise the resource consumption the software is coded such a way that the number of
 * additional maps for WINTERFAHR & CARISMA would get enabled and defined depending on the number
 * of modes that are indicated by the corresponding system constants.
 *$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
 *
 ****************************************************************************************************
 *
 *                               TORQUE DEMAND SELECTION
 *
 *     There are diffrent types of Trq selection logics depending on the following Variants:
 *
 *         Manual Transmission : Again there are two possibilities:
 *         --------------------     * Normal Drive Mode (also referred as Ecomatic Mode)
 *                                  * All Wheel Drive (AWD) mode
 *                              The torque demand in AWD Mode is read from a seperate Map and
 *                              is a relatively High demand than the Normal demand
 *                                       (because U need More POWER !!!)
 *
 *
 *         Automatic Transmission: Again there are three possibilities:
 *         ----------------------     * Normal Drive Mode (also referred as Ecomatic Mode)
 *                                    * All Wheel Drive (AWD) mode
 *                                    * Sport Mode (to Cruise!!!!)
 *
 *
 *     Also in both the above mentioned types there are again two different modes :
 *        * Conventional (Trq calculaions done considering Engine speed & Accped position)
 *        * Master Shift (Trq calculaions done considering Vehicle speed & Accped position)
 *
 ***************************************************************************************************
 *
 *     The selected Trq Selection Logic at any time may be known by the variables
 *                    "AccPed_numTrqVar_mp" & "AccPed_numTrqAct"
 *
 *              *******************************************************************************    *
 *              *                                                                             *    *
 *              * Different information in  "AccPed_numTrqVar_mp"                             *    *
 *              *                                                                             *    *
 *              * Description     : Bit positions of the message AccPed_numTrqVar_mp:         *    *
 *              *                   76543210                                                  *    *
 *              *                   XXXXXXXX   ( AccPed_numTrqVar_mp )                        *    *
 *              *                   ||||||||                                                  *    *
 *              *                      ||||'---- Sport Mode Behaviour is Active !             *    *
 *              *                      |||'----- All Wheel Drive (AWD) Mode Active !          *    *
 *              *                      |||                                                    *    *
 *              *                      ||'------ Master Shift Status (0: conventional )       *    *
                *                      ||                            (1: MasterShift  )       *    *
 *              *                      ||                                                     *    *
 *              *                      |'------- Set to true in case of mastershift           *    *
 *              *                      |________ Extended E--Drive is Active!                 *    *
 *              *                                                                             *    *
 *              * Remark         : The remaining bits(7,6,5) do not convey any                *    *
 *              *                  information as on now                                      *    *
 *              *                                                                             *    *
 *              *******************************************************************************    *
 *                                                                                                 *
 *                 Different information in  "AccPed_numTrqAct"                                    *
 *    --------------------------------------------------------------------------------------       *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||   Value       |             Information Conveyed                                   ||      *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||     0         |   Conventional normal drive with automatic gears                   ||      *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||     1         |   Conventional sport mode with automatic gears                     ||      *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||     2         |   Conventional reduction (AWD) with automatic gears                ||      *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||     5         |   Conventional mode with manual gears                              ||      *
 *   ||---------------|--------------------------------------------------------------------||      *
 *   ||     6         |   Extended E-Drive                                                 ||      *
 *   ||_______________|____________________________________________________________________||      *
 *    --------------------------------------------------------------------------------------       *
 *                                                                                                 *
 *          The Torque selection Logic is changed based on Current Driving Mode !                  *
 *                                                                                                 *
 ***************************************************************************************************
 */


    /* Local Variables for Desired Path Driving Behaviour */
    TrqSwtParam TrqSwtTrans; /* Struct containing Parameters for Torque Transition Function       */

    #if(ACCPED_INTPOL_SY == ACCPED_VN_INTPOL)
        /* to access high and low byte of word without shift operations                           */
        union
        {
            uint16 u16;
            byte_access u8;
        } GearSel;
    #endif

    /* Local Variables and Structures for Group Map Interpolation */
    const sint16 *map[5];    /* Pointers to used maps in calculation "set of maps"                */
                             /* ATTENTION: size must be equal or greater than number of           */
                             /* most maps building 3 dimensional map                              */
    #if(SPRTEXTD_SY > 0 && VEHM_TQTRANENA_SC == 0)
    SrvX_IntLimS16Param_t facIpoSprt_s;
    sint32 tiRmp;
    sint32 facIpoSprt;
    sint32 T1Rec;
    #endif
    sint16 facMap;           /* Weighing Factor of Maps                                           */
    sint16 rVnTrqEngPT1;     /* V/n ratio PT_rTraV2N additionally PT1 filtered                    */
    sint16 rVnTrqEngActv;    /* Active V/n ratio for selecting gear _MAPs to interpolate          */
    sint16 trqDesPull;       /* Desired Pull Torque                                               */
    sint16 trqDesEng;        /* Desired Wheel Torque in Conventional Manual Driving               */

	#if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL)
    uint8 flgDO;
	sint16 tqEngDO;
	uint8 flgGbxNPos;
	#endif

    sint16 trqDesEngNormal;  /* Desired Wheel Torque in Automatic Gear Normal Behaviour           */
    sint16 trqDesEngLow;     /* Desired Wheel Torque in Automatic Gear AWD Behaviour              */
    sint16 trqDesEngSport;   /* Desired Wheel Torque in Automatic Gear Sport Behaviour            */
    sint16 trqDesTransNew;   /* New Input to Torque Switch Transition Function                    */
    #if(HEVTYP_SY  >   0)
    sint16 trqExtd;          /* Torque for Extended E Drive                                       */
	bool elecDrvStgySel;      /* Selection of extended electric drive strategy                    */
    #endif
    sint16 nEng;             /* selected Rpm (Epm_nEng or PT_nClthFlt in case of Hybrid)          */
    sint16 nMap;             /* value of the curve AccPed_nStrtThd_CUR                            */

    /* Status Variables */
    
    bool stClutch;           /* Status of Clutch Open/Closed                                      */
    bool stSport;            /* Status of Sport Behaviour                                         */
    bool stSport_tmp;        /*                                                    */
    bool stSportSelection;   /* necessary condition f. AccPed_stSport_mp != 0                     */
    bool stCrCtlActive;      /* ACC/CrCtl active?                                                 */
    bool stCoType;           /* Status of Mastershift Behaviour                                   */
    bool stTipSlit;          /* status of TipSlit                                                 */
    uint8 numTrqVar;         /* Variant for Selection of Driving Behaviour                        */
    uint8 numTrqAct;         /* Driving Behaviour Number specifying the active behaviour          */
    uint8 stMSAccPed;        /* status of master shift                                            */
    /* Local Variables for Torque Transition Function                                             */
    bool swtTrqTrans;        /* Switch Position of Torque Switch                                  */
    MAP3D TrqEngMap3D;       /* struct containing input-values, axis points and "z-curve"         */
                             /* for 3-dimensional map "set of group maps"                         */
#if(SPRTEXTD_SY > 0 && VEHM_TQTRANENA_SC == 0 )
    tiRmp = 0;
    facIpoSprt = 0;
    T1Rec = 0;
#endif

#if(MSTSHFT_SY == 1)
    stMSAccPed = AccPed_stMS;
#else
    stMSAccPed = FALSE;
#endif

/*check if Hybrid is active*/
#if(HEVTYP_SY > 0)
    /*if Hybrid is active use Clutch-Speed for Epm_nEng*/
    nEng = PT_nClthFlt;
#else
    /*if Hybrid is not active use original Epm_nEng*/
    nEng = Epm_nEng;
#endif

    AccPed_nEng_mp = nEng;

#if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL)
    AccPed_tEng_mp = EngDa_tFld[AccPed_numEngTempVal_C];
#endif



#if (WNTR_SY == 1 && VEHM_TQTRANENA_SC == 0)
{

    sint16 rAPPWntrModeCurr;
    sint16 facAPPWntrModeCurr;
    sint16 rAPPWntrMode;


    rAPPWntrModeCurr = FACT_ONE;
    /* check is Winter drive request is active */
    if(DrvPrgSwt_bWntr != FALSE)
    {
        /* make sure that the index is a valid winter mode */
         /* choose the new APP ratio over the Mode0 map */
         rAPPWntrModeCurr = SrvX_IpoMapS16S16(nEng,
                                              ratioAPP,
                                              AccPed_rAPPWntrMode0_MAP);

         /* find the winter mode0 factor depending on current engaged gear */
         facAPPWntrModeCurr = SrvX_IpoMapS16S16(nEng,
                                                Tra_numGear,
                                                AccPed_facAPPWntrMode0_MAP);

         rAPPWntrModeCurr = SrvB_MulDiv16(rAPPWntrModeCurr, facAPPWntrModeCurr, FACT_RES_REV_LOW);


        /* indicate the reevaluated APP ratio for the current driving mode */
        AccPed_rAPPWntrCurr_mp = rAPPWntrModeCurr;

        /* at any point of time the reevaluated APP ratio should never go above the original ratio */
        rAPPWntrModeCurr = SrvB_Min_S16(ratioAPP, rAPPWntrModeCurr);

    }
    else
    {
        /* when not active just consider the original ratio */
        rAPPWntrModeCurr = ratioAPP;

        /* just to refresh the display */
        AccPed_rAPPWntrCurr_mp = ratioAPP;
    }


         /* since no change active use the current ratio calculated */
         rAPPWntrMode = rAPPWntrModeCurr;

    /*future calculations must use the new ratio */
    ratioAPP = (sint16)SrvX_RampSwitch(APP_r,                            /* TRUE position                 */
                               rAPPWntrMode,                     /* FALSE position                */
                               (APP_stKD && AccPed_swtActvKD_C), /* switch position               */
                               &AccPed_rAPPWntrRmp,              /* Pointer to parameter structure*/
                               &RampState_rAPP,                  /* current state of ramp         */
                               &RampFlag_rAPP,                   /* flag for old switch position  */
                                                                 /* and ramp activation state     */
                               DT);

}
#endif

    AccPed_rAPP = ratioAPP;


    /* Initialise Torque Variables to TRQ_ZERO - Desired Path */
    /* Note that unlike EDC16 all calculations are in terms of Inner Trq. The return torque of    */
    /* the inline function is multiplied with PowerTrain and Differential ratio and converted to  */
    /* wheel torque in the .c file                                                                */
    trqDesEng       = TRQ_ZERO;
    trqDesEngNormal = TRQ_ZERO;
    trqDesEngLow    = TRQ_ZERO;
    trqDesEngSport  = TRQ_ZERO;
    trqDesTransNew  = TRQ_ZERO;
    #if(HEVTYP_SY  >   0)
    trqExtd         = TRQ_ZERO;
    #endif

    /* Initialise values of PT1 Filtered Output for calculation of v/n ratio */
    rVnTrqEngPT1    = PT_rTraV2N;
    rVnTrqEngActv   = rVnTrqEngPT1;

    /* Initialise the value of Switch position of Torque Switch */
    swtTrqTrans = FALSE;

    /* Assign Parameters for Torque Transition Function to Local Structure */
    TrqSwtTrans.swtType   = (bool)AccPed_swtTrqTransType_C;
    TrqSwtTrans.stRamp    = (bool)AccPed_swtTrqRampEna_C;
    TrqSwtTrans.dfacSlope = AccPed_dfacRampSlope_C;

    /* Initialising the value of Variant and Active Driving Behaviour */
    numTrqVar = ACCPED_TRQVAR_CONORM;
    numTrqAct = ACCPED_TRQACT_MTCONORMAL;

    /* If gearbox is not of manual type, and Sport Mode is wanted, then we are allowed to switch
     *  to this mode (stSport != 0) only if certain side conditions hold
     */
    if (AccPed_swtSportIfCrCtl_C)
    {
        /* if AccPed_swtSportIfCrCtl_C=1 switching to sport mode is independent of CrCtl */
        stCrCtlActive = 0;
    }
    else
    {
        /* if AccPed_swtSportIfCrCtl_C=0 check if CrCtl is governing */
        stCrCtlActive = (bool)(ACCI_stCrCtl == ACCI_ACTIVE);
    }
    stSportSelection = (bool)SrvB_TstBitInMask(Gbx_stGearLvrMsk,AccPed_stGearLvrSelSprt_C);

    /*Finding the TipSlit Position*/
    /*TipSlit position is detected,If Gbx_stGearLvr =14 0R Gbx_stGearLvr =10 OR Gbx_stGearLvr =11 */

    stTipSlit = (bool)SrvB_TstBitInMask(Gbx_stGearLvrMsk,AccPed_stGearLvrSelTipSlit_C);


    if( AccPed_swtTipSlitIsSport_C )
    {
        stSportSelection = (stSportSelection || stTipSlit);
    }
    stSport_tmp = (bool)((PT_stTraType != GEARBX_TYPE_MT) &&
                     !stCrCtlActive                   &&
                      stSportSelection);

    if( AccPed_swtSprtOnlyInTipSlit_C )
    {
        stSport = stTipSlit;
    }
    else
    {
        stSport = stSport_tmp;
    }



    /* If Driving Mode is Mastershift then write status of Gear Lever Position to stCoType  */
    /* MISRA RULE 33 VIOLATION:The right hand operand of '&&' or '||' has side effects  */
    stCoType = (bool)((stMSAccPed     == CODT_SWTCOTYPE_MSFT) &&
                      (!(PT_stTraType  == TRA_MT))      &&
                      (!(( ( Gbx_stGearLvr == GBX_GEARLVR_N ) ||
                           ( Gbx_stGearLvr == GBX_GEARLVR_R ) ||
                           ( Gbx_stGearLvr == GBX_GEARLVR_P ) )||
                        (stTipSlit)                             ||
                        (!DSM_GetDscPermission(FId_AccPedVel))
                       ))
                      );

    #if(SPRT_SY == 1)
        stSport = FALSE;
    #endif
    AccPed_stSport_mp =  stSport_tmp;
    AccPed_stTipSlit_mp = stTipSlit;

    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
         AccPed_stCoType = stCoType;;
    }
    #endif
    #if(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_stCoType_mp =  stCoType;
    }
    #endif


    /**********************************************************************************************
    *
    *   Selection of Driving Behaviour Torque and Calculation of Pull Torque
    *
    **********************************************************************************************/

    /* If Gearbox is of Manual Type OR Driving Mode is not Mastershift */
    if((PT_stTraType == TRA_MT) ||
       (!(stCoType)) ||
       ((stMSAccPed == CODT_SWTCOTYPE_MSFT) && PT_stTraLoRng))
    {
        /****************** CONVENTIONAL DRIVING MODE WITH MANUAL GEAR ****************************/

        /* Get Status of Clutch Open/Closed */
        stClutch = SrvB_GetBit(Clth_st
                               ,CLTH_ST_OPN_BP
                              );

        /* State of SR flip flop when RESET input is HIGH */
        if(DSM_GetDscPermission(FId_AccPedVel) && (VehV_v < AccPed_vrVnFreezeMin_C))
        {
            /* Flip-Flop Output Q(n) = 0 */
            swtrVnFreeze = FALSE;
        }
        /* when SET input is HIGH */
        else
        {
            /* MISRA RULE 33 VIOLATION:The right hand operand of '&&' or '||' has side effects  */
            if(AccPed_swtrVnFreeze_C && !DSM_GetDscPermission(FId_AccPedVel))
            {
                /* Flip-Flop Output Q(n) = 1 */
                swtrVnFreeze = TRUE;
            }
        }

        if(swtrVnFreeze)
        {
            rVnTrqEngActv = rVnTrqEngActvOld;
        }
        else
        {
            /* Clutch signal evaluation is enabled AND Clutch Pedal is not pressed */
            if(!stClutch || AccPed_swtrVnFltEna_C)
            {
                /* The Driver has just released the Clutch Pedal (Falling Edge) */
                if( stLstConvCD )
                {
                    /* Last clutch switch state was "pressed", current state is released:   */
                    /* (Re)init PT1 state to current V/n ratio                              */
                    SrvX_PT1SetState(&PT1StateRVnTrqEngVn, PT_rTraV2N);
                }

                /* Additional PT1 filter for V/n ratio for gear dependend driveability */
                rVnTrqEngPT1 = SrvX_PT1S16(PT_rTraV2N, &PT1StateRVnTrqEngVn, AccPed_tiVnTrqEngPT1_C, DT);

                /* Additionally PT1 filtered V/n ratio is active V/n ratio */
                rVnTrqEngActv = rVnTrqEngPT1;
            }

            /* Clutch Pedal is pressed OR the feature is disabled */
            else
            {
                /* current V/n ratio becomes the active ratio to select */
                /* the appropriate Grouped Map */
                rVnTrqEngActv = PT_rTraV2N;
            }

            /* Save current value of v/n ratio */
            rVnTrqEngActvOld = rVnTrqEngActv;
        }

        /* Save current clutch switch state for next cycle */
        stLstConvCD = stClutch;


/*
 ***************************************************************************************************
 *    In case of an active AWD mode the Torque is always chosen from a Low Range map, which is
 * especially menat only for this situation.
 *    In other cases when AWD is not active, the current Gear is determined by the Recieved
 * V/N ratio over the curve "AccPed_stMapSel_CUR". In case the current gear estimated is a perfect
 * integer (b/w # 0-6), then the Trq demand is read from the corresponding "AccPed_trqEng#_MAP".
 * Whenever the V/N ratio does not exactly correspond to any integral Gear ratio (this situation
 * may occur when the shifting is still in progress), from the intrapolation of the two maps,
 * depending on the curve output.
 * Eg: if the output of the AccPed_stMapSel_CUR curve is "2.6", then the Trq demand is chosen
 * by intrapolation of AccPed_trqEng2_MAP & AccPed_trqEng3_MAP. Here the weighing factor is also
 * important (0.6 in this Eg.), which tells the factor for choosing the Trq values.
 ***************************************************************************************************
 */

      #if(LORNGTYP_SY>0  && VEHM_TQTRANENA_SC == 0)
      AccPed_bLoRng=DrvPrgSwt_bLoRng;
      #else
      AccPed_bLoRng=PT_stTraLoRng;
      #endif

        /* if AWD is active, switch over to special torque MAP */
        if (AccPed_bLoRng != FALSE)
        {
          #if(LORNGTYP_SY>0)
            TrqEngMap3D.flag = ACCPED_CURSELECT ;
            /* Assign Engine Speed as input X to the Maps */
            TrqEngMap3D.x = nEng;
            /* Assign Accelerator Pedal Ratio for Desired Path as input Y to the Maps */
            TrqEngMap3D.y = ratioAPP;
             /* Assign the calculated V/N Ratio as input Z to the Group Maps */
            TrqEngMap3D.z_x = VehV_v;
            TrqEngMap3D.z_y = 0;
             /* Assign the number of maps to the local structure */
            TrqEngMap3D.num_maps = ACCPED_NUMMAPS_VEL;      /* map 0-1 */

            /* Assign the Curve for slecting the Map(s) for torque interpolation */
            TrqEngMap3D.z_parmsel = AccPed_facIpoVehV_CUR;
             /* Assign the Maps */
             map[0] = &AccPed_trqEngLow_MAP[0];
             map[1] = &AccPed_trqEngLowFst_MAP[0];

            /* Actual Interpolation of Torque from Set of Maps for Desired Path                  */
            trqDesEng = AccPed_CalcSetOfMaps(TrqEngMap3D            /* input values, x,y,z-axis  */
                                            ,map                    /* pointer to maps           */
                                            ,&(MapSel)              /* pointer to map selection  */
                                           );
          #else
           /* Calculate the Inner Torque for AWD Behaviour - Desired Path */
            trqDesEng = SrvX_IpoMapS16S16(nEng
                                         ,ratioAPP
                                         ,AccPed_trqEngLow_MAP
                                         );
         #endif
         trqDesEngLow=trqDesEng;
         }
        else
        /* torque calculation for Manual Gearshift Transmission */
        {
            /* BEGIN INTERPOLATION OF TORQUE FROM 3 DIMENSIONAL MAPS */

            /* Assign Engine Speed as input X to the Maps */
            TrqEngMap3D.x = nEng;
            /* Assign Accelerator Pedal Ratio for Desired Path as input Y to the Maps */
            TrqEngMap3D.y = ratioAPP;

            #if(ACCPED_INTPOL_SY == ACCPED_VN_INTPOL)
            /* interpolation of driving behaviour maps via v/n-ratio */
                 TrqEngMap3D.flag = ACCPED_CURSELECT;
                /* Assign the calculated V/N Ratio as input Z to the Group Maps */
                TrqEngMap3D.z_x =  rVnTrqEngActv;
                TrqEngMap3D.z_y =  0;
                /* Assign the number of maps to the local structure */
                TrqEngMap3D.num_maps = ACCPED_NUMMAPS;  /* map 1-4, map 0 is not used */
                /* Assign the Curve for slecting the Map(s) for torque interpolation */
                TrqEngMap3D.z_parmsel = AccPed_stMapSel_CUR;

                /* Assign the Maps */
                map[0] = &AccPed_trqEng1_MAP[0];    /* short-term solution to avoid error because of access to map[0] */
                                                    /* --> should be removed as soon as there exits a protection      */
                                                    /*     against access to map[0]                                   */
                map[1] = &AccPed_trqEng1_MAP[0];
                map[2] = &AccPed_trqEng2_MAP[0];
                map[3] = &AccPed_trqEng3_MAP[0];
                map[4] = &AccPed_trqEng4_MAP[0];

            #else   /* #if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL) */
            /* interpolation of driving behaviour maps via vehicle speed */

                TrqEngMap3D.flag = ACCPED_MAPSELECT;
                /* Assign the calculated V/N Ratio as input Z to the Group Maps */
                TrqEngMap3D.z_x = VehV_v;
                TrqEngMap3D.z_y = EngDa_tFld[AccPed_numEngTempVal_C];
                /* Assign the number of maps to the local structure */
                TrqEngMap3D.num_maps = ACCPED_NUMMAPS_VEL;      /* map 0-1 */
                /* Assign the Curve for slecting the Map(s) for torque interpolation */
                TrqEngMap3D.z_parmsel =   AccPed_facMapVSel_MAP;

                /* Assign the Maps */
                map[0] = &AccPed_trqEng0_MAP[0];
                map[1] = &AccPed_trqEng1_MAP[0];

            #endif

            /* Actual Interpolation of Torque from Set of Maps for Desired Path                  */
            trqDesEng = AccPed_CalcSetOfMaps(TrqEngMap3D            /* input values, x,y,z-axis  */
                                            ,map                    /* pointer to maps           */
                                            ,&(MapSel)              /* pointer to map selection  */
                                           );

            #if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL)

               #if (GBXNPOS_SY > 0)

            		flgGbxNPos = (Gbx_stNPos == 0)? TRUE : FALSE;

               #else

            		flgGbxNPos = TRUE;

               #endif

			   flgDO = (uint8)(((SrvB_GetBit(Clth_st, CLTH_ST_OPN_BP)) && (!(SrvB_GetBit(Clth_st, CLTH_ST_AUTOSTRT_BP))))
													&& (VehV_v < AccPed_vDovMin_C) && (flgGbxNPos));

			   tqEngDO = SrvX_IpoMapS16S16(nEng, ratioAPP, AccPed_tqEngDO_MAP);

			   AccPed_dtqDORmpStruct.SlopePos = AccPed_dtqEngDOPos_C;

			   AccPed_dtqDORmpStruct.SlopeNeg = AccPed_dtqEngDONeg_C;

			   trqDesEng = (sint16) SrvX_RampSwitch(tqEngDO,
									trqDesEng
								   ,flgDO
								   ,&AccPed_dtqDORmpStruct
								   ,&tqDOInrDes
								   ,&flgDOCor
								   ,DT
									);

            #endif
        }

        /* check if Winter drive mode is available in the system */
        #if(WNTR_SY == 1  && VEHM_TQTRANENA_SC ==0 )
        {


                /* Check if presently there is an active winter drive mode */
                if(DrvPrgSwt_bWntr != FALSE)
                {
                    trqDesEng = SrvX_IpoMapS16S16(nEng
                                                      ,ratioAPP
                                                      ,AccPed_trqEng4_MAP
                                                      );
                }
                else
                {
                    /* take the already calculated value of trqDesEng */
                }


        }
        #endif

    }

    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
       /*Update to message */
       AccPed_rVnTrqEngActv =  rVnTrqEngActv;
    }
    #endif
    #if(VMD_LEADPTHCALCENA_SY == 0)
    {
        /*update to measuring piont to maintain visiblity of the value*/
        AccPed_rVnTrqEngActv_mp =  rVnTrqEngActv;
    }
    #endif


    /* If Gearbox is not of Manual Type */
    if(!(PT_stTraType == TRA_MT))
    {
        /******************************************************************************************
        *                                                                                         *
        *               Calculation of Pull Torque in Automatic Transmission Vehicles             *
        *    ----------------------------------------------------------------------------------   *
        *                                                                                         *
        *    This section of the software is executed only for vehicles with Automatic Gear and   *
        *    describes the Actual Driving Behaviour selection, Torque Transition and finally the  *
        *    calculation of Pull Torque. The whole section is organised in FIVE steps as follows: *
        *                                                                                         *
        *    Step 1 - Calculation of Driving Behaviour Variant for selection of Driving Behaviour *
        *    Step 2 - Mapping of Driving Behavior Variant to Actual Driving Behaviour             *
        *    Step 3 - Calculation of Current (New) Torque  of the Active Driving Behaviour        *
        *    Step 4 - Evaluation of Torque Switch Position and Calculation of Freeze Torque       *
        *    Step 5 - Calculation of Pull Torque using Torque Transition Switch                   *
        *                                                                                         *
        ******************************************************************************************/

        /* Step 1 - Calculation of Driving Behaviour Variant for selection of Driving Behaviour */
        /* ------------------------------------------------------------------------------------ */
        if(stSport)
        {
            /* Store status of Sport Behaviour in Variant */
            SrvB_SetBit(numTrqVar, ACCPED_STSPORT_BP);
        }
        else
        {
            /* Store status of Sport Behaviour in Variant */
            SrvB_ClrBit(numTrqVar, ACCPED_STSPORT_BP);
        }

        if(AccPed_bLoRng)
        {
            /* Store status of AWD Behaviour in Variant */
            SrvB_SetBit(numTrqVar, ACCPED_STAWD_BP);
        }
        else
        {
            /* Store status of AWD Behaviour in Variant */
            SrvB_ClrBit(numTrqVar, ACCPED_STAWD_BP);
        }

        if(stCoType)
        {
            /* Store status of Mastershift Behaviour in Variant */
            SrvB_SetBit(numTrqVar, ACCPED_STMS_BP);
        }
        else
        {
            /* Store status of Mastershift Behaviour in Variant */
            SrvB_ClrBit(numTrqVar, ACCPED_STMS_BP);
        }

        if(!(stMSAccPed == CODT_SWTCOTYPE_MSFT))
        {
            /* Store status of Conventional Behaviour in Variant */
            SrvB_SetBit(numTrqVar, ACCPED_STCO_BP);
        }
        else
        {
            /* Store status of Conventional Behaviour in Variant */
            SrvB_ClrBit(numTrqVar, ACCPED_STCO_BP);
        }

        /*  For Storing the status of Extended E-Drive Behaviour in Variant */
        #if(HEVTYP_SY   >   0)
        switch (AccPed_swtSelExtElecDrvStgy_C)
        {

                case 1:
                    elecDrvStgySel = CoPOM_bExtdElecDrvStgyTmp;
                    break;

                case 2:
                    elecDrvStgySel = CoPOM_bExtdElecDrvStgy;
                    break;

                default:
                    elecDrvStgySel= FALSE;
					break;

        }

        if(((elecDrvStgySel) > 0) ||
           ((GET_CoPOM_bFrstStrtStgy) && (SrvB_GetBit(AccPed_swtFrstStrt_C, 0))))
        {
            /* Store status of Extended E-Drive Behaviour in Variant */
            SrvB_SetBit(numTrqVar, ACCPED_EXTDEDRV_BP);
        }
        else
        {
            /* Store status of Extended E-Drive Behaviour in Variant */
            SrvB_ClrBit(numTrqVar, ACCPED_EXTDEDRV_BP);
        }
        #endif

        /* Step 2 - Mapping of Driving Behavior Variant to Actual Driving Behaviour */
        /* ------------------------------------------------------------------------ */
        /* Selection of Driving Behaviour according to Driving Behaviour Number */
        switch(numTrqVar)
        {
            /* If Sport Inactive, AWD Inactive and Mastershift Behaviour is disabled */
            case ACCPED_TRQVAR_MSNORMINV:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport Active, AWD Inactive and Mastershift Behaviour is disabled */
            case ACCPED_TRQVAR_MSSPORTINV:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport Inactive, AWD Active and Mastershift Behaviour is disabled */
            case ACCPED_TRQVAR_MSAWDINV:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport Active, AWD Active and Mastershift Behaviour is disabled */
            case ACCPED_TRQVAR_MSAWDSPORTINV:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport Inactive, AWD Inactive and Mastershift Behaviour is enabled */
            case ACCPED_TRQVAR_MSNORM:
            {
                /* Mastershift Driving Mode with Normal Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATMSNORMAL;
                break;
            }

            /* If Sport Active, AWD Inactive and Mastershift Behaviour is enabled */
            case ACCPED_TRQVAR_MSSPORT:
            {
                /* Mastershift Driving Mode with Sport Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATMSSPORT;
                break;
            }

            /* If Sport Inactive, AWD Active and Mastershift Behaviour is enabled */
            case ACCPED_TRQVAR_MSAWD:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport Active, AWD Active and Mastershift Behaviour is enabled */
            case ACCPED_TRQVAR_MSAWDSPORT:
            {
                /* Conventional Driving Mode in Manual Gear is selected */
                numTrqAct = ACCPED_TRQACT_MTCONORMAL;
                break;
            }

            /* If Sport inactive, AWD inactive and Conventional Behaviour is enabled */
            case ACCPED_TRQVAR_CONORM:
            {
                /* Conventional Driving Mode in Automatic Gear &
                Normal Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATCONORMAL;
                break;
            }

            /* If Sport Active, AWD inactive and Conventional Behaviour is enabled */
            case ACCPED_TRQVAR_COSPORT:
            {
                /* Conventional Driving Mode in Automatic Gear &
                Sport Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATCOSPORT;
                break;
            }

            /* If Sport Active, AWD Active and Conventional Behaviour is enabled */
            case ACCPED_TRQVAR_COAWD:
            {
                /* Conventional Driving Mode in Automatic Gear &
                AWD Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATCOAWD;
                break;
            }

            /* If Sport Active, AWD Active and Conventional Behaviour is enabled */
            case ACCPED_TRQVAR_COAWDSPORT:
            {
                /* Conventional Driving Mode in Automatic Gear &
                AWD Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_ATCOAWD;
                break;
            }

            #if(HEVTYP_SY  >   0)
            /* If E-Drive Active and Conventional Behaviour is enabled  */
            case ACCPED_TRQVAR_CONORMEDRV:

            /* If E-Drive Active, AWD Active and Conventional Behaviour is enabled  */
            case ACCPED_TRQVAR_COSPORTEDRV:

            /* If E-Drive Active and Mastership Behaviour is enabled  */
            case ACCPED_TRQVAR_MSEDRV:

            /* If E-Drive Active, AWD Active and Mastership Behaviour is enabled  */
            case ACCPED_TRQVAR_MSEDRVSPORT:
            {
                /* Extended E-Drive Driving Behaviour is selected */
                numTrqAct = ACCPED_TRQACT_EDRV;
                break;
            }
            #endif

            /* No Other cases are logically possible */
            default:
            {
                break;
            }

        }

        /* Step 3 - Calculation of Current (New) Torque  of the Active Driving Behaviour */
        /* ----------------------------------------------------------------------------- */

        #if(ACCPED_INTPOL_SY == ACCPED_VN_INTPOL)
            /* Calculate the Gear Selection used for drive off calculation                        */
            /* MapSel.lb describes the weighting factor                                           */
            GearSel.u16 = (uint16)SrvX_IpoCurveS16( rVnTrqEngActv,
                                                    AccPed_stMapSel_CUR);
            MapSel.hb = GearSel.u8.hb;
            MapSel.lb = GearSel.u8.lb;
        #endif

        /* Select the Active Driving Behaviour for Torque Calculation                             */
        switch(numTrqAct)
        {
            /*********** CONVENTIONAL DRIVING MODE WITH AUTOMATIC GEAR (Normal Behaviour) *********/
            case ACCPED_TRQACT_ATCONORMAL:
            {

                #if(ACCPED_INTPOL_SY == ACCPED_VN_INTPOL)
                /* interpolation of driving behaviour maps via v/n-ratio */

                    /* Calculate the Inner Torque for Normal Behaviour - Desired Path */
                    trqDesEngNormal = SrvX_IpoMapS16S16(nEng
                                                       ,ratioAPP
                                                       ,AccPed_trqEng1_MAP
                                                       );

                #else   /* #if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL) */
                /* interpolation of driving behaviour maps via vehicle speed */

                    /* BEGIN INTERPOLATION OF TORQUE FROM 3 DIMENSIONAL MAPS */
                    TrqEngMap3D.flag = ACCPED_MAPSELECT ;
                    /* Assign Engine Speed as input X to the Maps */
                    TrqEngMap3D.x = nEng;
                    /* Assign Accelerator Pedal Ratio for Desired Path as input Y to the Maps */
                    TrqEngMap3D.y = ratioAPP;
                    /* Assign the calculated V/N Ratio as input Z to the Group Maps */
                    TrqEngMap3D.z_x = VehV_v;
                    TrqEngMap3D.z_y = EngDa_tFld[AccPed_numEngTempVal_C];
                    /* Assign the number of maps to the local structure */
                    TrqEngMap3D.num_maps = ACCPED_NUMMAPS_DYNLIM;      /* map 0-1 */
                    /* Assign the Curve for slecting the Map(s) for torque interpolation */
                    if(ACCI_bDODynLim)
                    {
                        TrqEngMap3D.z_parmsel =   AccPed_facMapVSelDynLim_MAP;
                    }
                    else
                    {
                        if (DrvPrgSwt_bSprt != FALSE  && VEHM_TQTRANENA_SC == 0 )
						{
							TrqEngMap3D.z_parmsel =   AccPed_facMapVSelSpt_MAP;
						}
						else
						{
							TrqEngMap3D.z_parmsel =   AccPed_facMapVSel_MAP;
						}
                    }

                    /* Assign the Maps */
                    map[0] = &AccPed_trqEng0_MAP[0];
                    map[1] = &AccPed_trqEng1_MAP[0];
                    map[2] = &AccPed_trqEngDynLim1_MAP[0];

                    /* Actual Interpolation of Torque from Set of Maps for Desired Path (normal behaviour) */
                    trqDesEngNormal = AccPed_CalcSetOfMaps(TrqEngMap3D      /* input values, x,y,z-axis    */
                                                          ,map              /* pointer to maps             */
                                                          ,&(MapSel)        /* pointer to map selection    */
                                                          );

                #endif

                /* Assign the Desired Conventional Pull Torque as the Input 2 to the Torque Switch */
                trqDesTransNew = trqDesEngNormal;

                break;
            }

            /************** CONVENTIONAL DRIVING MODE WITH AUTOMATIC GEAR (Sport Behaviour) ******/
            case ACCPED_TRQACT_ATCOSPORT:
            {

                #if(ACCPED_INTPOL_SY == ACCPED_VN_INTPOL)
                /* interpolation of driving behaviour maps via v/n-ratio */

                    /* Calculate the Inner Torque for Sport Behaviour - Desired Path                  */
                    trqDesEngSport = SrvX_IpoMapS16S16(nEng
                                                      ,ratioAPP
                                                      ,AccPed_trqEng2_MAP
                                                      );

                #else   /* #if(ACCPED_INTPOL_SY == ACCPED_VEL_INTPOL) */
                /* interpolation of driving behaviour maps via vehicle speed */

                    /* BEGIN INTERPOLATION OF TORQUE FROM 3 DIMENSIONAL MAPS */
                     TrqEngMap3D.flag = ACCPED_MAPSELECT;
                    /* Assign Engine Speed as input X to the Maps */
                    TrqEngMap3D.x = nEng;
                    /* Assign Accelerator Pedal Ratio for Desired Path as input Y to the Maps */
                    TrqEngMap3D.y = ratioAPP;
                    /* Assign the calculated V/N Ratio as input Z to the Group Maps */
                     TrqEngMap3D.z_x = VehV_v;
                      TrqEngMap3D.z_y = EngDa_tFld[AccPed_numEngTempVal_C];
                    /* Assign the number of maps to the local structure */
                    TrqEngMap3D.num_maps = ACCPED_NUMMAPS_DYNLIM;      /* map 2-3 */
                    /* Assign the Curve for slecting the Map(s) for torque interpolation */
                    if(ACCI_bDODynLim)
                    {
                        TrqEngMap3D.z_parmsel =   AccPed_facMapVSelDynLim_MAP;
                    }
                    else
                    {
						if (DrvPrgSwt_bSprt != FALSE)
						{
							TrqEngMap3D.z_parmsel =   AccPed_facMapVSelSpt_MAP;
						}
						else
						{
                        	TrqEngMap3D.z_parmsel =   AccPed_facMapVSel_MAP;
						}
                    }

                    /* Assign the Maps */
                    map[0] = &AccPed_trqEng2_MAP[0];
                    map[1] = &AccPed_trqEng3_MAP[0];
                    map[2] = &AccPed_trqEngDynLim0_MAP[0];

                    /* Actual Interpolation of Torque from Set of Maps for Desired Path (normal behaviour) */
                    trqDesEngSport = AccPed_CalcSetOfMaps(TrqEngMap3D       /* input values, x,y,z-axis    */
                                                         ,map               /* pointer to maps             */
                                                         ,&(MapSel)         /* pointer to map selection    */
                                                         );

                #endif

                /* Assign the Desired Conventional Pull Torque as the Input 1 to the Torque Switch*/
                trqDesTransNew = trqDesEngSport;

                break;
            }

            /************** CONVENTIONAL DRIVING MODE WITH AUTOMATIC GEAR (AWD Behaviour) ********/
            case ACCPED_TRQACT_ATCOAWD:
            {

                /* Assign the Desired Conventional Pull Torque as the Input 1 to the Torque Switch*/
                trqDesTransNew = trqDesEngLow;

                break;
            }

            /********************** CONVENTIONAL DRIVING MODE (Manual Gear) **********************/
            case ACCPED_TRQACT_MTCONORMAL:
            {
                /* Assign the Desired Conventional Pull Torque as the Input 1 to the Torque Swt   */
                trqDesTransNew = trqDesEng;

                break;
            }

            #if(HEVTYP_SY   >   0)
            /********************** Extended E Driving MODE ***************************************/
            case ACCPED_TRQACT_EDRV:
            {
                /*   Calculate the Required Torque    */
                trqExtd  =   SrvX_IpoMapS16S16(nEng
                                              ,ratioAPP
                                              ,AccPed_trqExtdElecDrv_MAP
                                              );
                /* Assign the Torque as the Input 6 to the Torque Swt   */
                trqDesTransNew  =   trqExtd;

                break;
            }
            #endif

            /* No other cases are logically possible */
            default:
            {
                break;
            }

        }

        if ((numTrqAct != ACCPED_TRQACT_ATCOAWD) && (Tra_numGear == REVGEAR1))
        {
            trqDesTransNew = SrvX_IpoMapS16S16(nEng
                                               ,ratioAPP
                                               ,AccPed_trqEngRev_MAP
                                               );

            AccPed_trqDesEngRev_mp = trqDesTransNew;
        }
        else
        {
            AccPed_trqDesEngRev_mp = TRQ_ZERO;
        }

        /* check if Winter drive mode is available in the system */
        #if(WNTR_SY == 1  && VEHM_TQTRANENA_SC == 0)
        {
            /* if Winter Drive mode is active, always use the Eng4 map for torque calculation */
            if(DrvPrgSwt_bWntr != FALSE)
            {
                trqDesTransNew = SrvX_IpoMapS16S16(nEng
                                                  ,ratioAPP
                                                  ,AccPed_trqEng4_MAP
                                                  );

                AccPed_trqDesEngWntr_mp = trqDesTransNew;
            }
            else
            {
                AccPed_trqDesEngWntr_mp = TRQ_ZERO;
            }
        }
        #endif

        /* Step 4 - Evaluation of Torque Switch Position and Calculation of Freeze Torque */
        /* ------------------------------------------------------------------------------ */
        #if(HEVTYP_SY  >   0)
        AccPed_trqExtdElecDrv_mp =  trqExtd;
        #endif
        AccPed_trqDesTransNew_mp =  trqDesTransNew;
        AccPed_facTrqDesSwtIn_mp =  TrqDesSwt.facTrq;
        AccPed_rTrqDesSwtIn_mp   =  TrqDesSwt.rDemVal;

        /* Evaluate the switch position */
        swtTrqTrans = (bool)!(numTrqAct == numTrqActOld);

        /* Update trq2 Input if switch is to be made active */
        if(swtTrqTrans)
        {
            trqDesTransFreeze = trqDesOut;
        }


        /* Value of Torque Output of the Torque Transition Function freezed at the last change in
           Driving Behaviour                                                                      */
        AccPed_trqDesTransFreeze_mp = trqDesTransFreeze;

        /* Step 5 - Calculation of Pull Torque using Torque Transition Switch */
        /* ------------------------------------------------------------------ */

        /* Perform the Torque Transition Function for Desired Path */
        trqDesOut = AccPed_trqTransSwt(trqDesTransNew
                                      ,trqDesTransFreeze
                                      ,swtTrqTrans
                                      ,ratioAPP
                                      ,&TrqDesSwt
                                      ,&TrqSwtTrans
                                      ,(uint32)DT
                                       );

        /* Update the value of Old State of the Torque Transition switch */
        numTrqActOld = numTrqAct;

       /* Output Torque from the Torque Transition Function                                       */
        AccPed_trqDesEngAutomatic_mp =  trqDesOut;

       /* Output Factor from the Torque Transition Function                                       */
        AccPed_facTrqDesSwtOut_mp =  TrqDesSwt.facTrq;

        /* Internally stored Accelerator Pedal Ratio Output from the Torque Transition Function   */
        AccPed_rTrqDesSwtOut_mp =  TrqDesSwt.rDemVal;

        /* Copy Desired Torque value from Torque Transition Switch */
        trqDesPull = trqDesOut;

    }
    /* Conventional Driving Mode with Manual Gear is selected */
    else
    {
        /* Copy Desired Torque value from Conventional Behaviour */
        trqDesPull = trqDesEng;
    }

    /* Copy local variables to messages */
    #if(VMD_LEADPTHCALCENA_SY == 1)
    {
        /*Update to message */
        AccPed_numTrqAct =  numTrqAct;
    }
    #endif
    #if(VMD_LEADPTHCALCENA_SY == 0)
    {
       /*update to measuring piont to maintain visiblity of the value*/
        AccPed_numTrqAct_mp =  numTrqAct;
    }
    #endif

    /* Convert the value of Weighing Factor to unit Fact for measurement */
    facMap = SrvB_MulDiv16((sint32)MapSel.lb
                          ,FACT_ONE
                          ,ROOM_RES);


    /* Update the measuring points */
    /* Calculated Driver Demand torque for desired path (returned to .c file)                     */
    AccPed_trqDesEngPull_mp   = trqDesPull;

    /* Torque Output when vehicle is in Conventional Driving Mode with Manual Gear                */
    AccPed_trqDesEngManual_mp       = trqDesEng;

    /* Torque output when Normal Driving Behaviour is selected in Automatic Driving Behaviour     */
    AccPed_trqDesEngNormal_mp = trqDesEngNormal;

    /* Torque Output when Sport Driving Behaviour is selected in Conventional Automatic Gear      */
    AccPed_trqDesEngSport_mp  = trqDesEngSport;

    /* Torque output from the Grouped Maps when AWD Driving Behaviour is selected                 */
    AccPed_trqDesEngLow_mp    = trqDesEngLow;
    /* Additionally PT1 filtered V/n ratio                                                        */
    AccPed_rVnTrqEngPT1_mp    = rVnTrqEngPT1;

    /* Variant to select the Driving Behaviour                                                    */
    AccPed_numTrqVar_mp       = numTrqVar;

    /* Integral part of the Output of the curve AccPed_stMapSel_CUR                              */
    AccPed_numMapSel_mp       = MapSel.hb;

    /*Fractional Part of the output of the curve AccPed_stMapSel_CUR                             */
    AccPed_facMapSel_mp       =  facMap;

/*  */
#if (EFFMODACTVN_SC > 0 && VEHM_TQTRANENA_SC == 0)
{
    sint16 facPullDrvPrgEffMod = FACTLOW_ONE;  /* DrvPrgSwt_bEffMod == TRUE */
    uint8 facPullDrvPrgEffMod_tempFac;
    sint16 facPullDrvPrgEffMod_tempHi;
    sint16 facPullDrvPrgEffMod_tempLo;

    if (DrvPrgSwt_bEffMod != FALSE)
    {
        AccPed_vVehVEffMod = (uint8) (abs_S16(VehV_v) >> 7);
        /* choose the interpolation factor over vehicle speed */
        facPullDrvPrgEffMod_tempFac = SrvX_IpoCurveU8( AccPed_vVehVEffMod,
                                          AccPed_facDrvPrgEffModVSel_CUR);

        /* choose the factor over the efficiency mode low map */
        facPullDrvPrgEffMod_tempLo = SrvX_IpoMapS16S16(nEng,
                                          ratioAPP,
                                          AccPed_facDrvPrgEffModLo_MAP);

        /* choose the factor over the efficiency mode high map */
        facPullDrvPrgEffMod_tempHi = SrvX_IpoMapS16S16(nEng,
                                          ratioAPP,
                                          AccPed_facDrvPrgEffModHi_MAP);

        /* interpolation between factor maps dependent on vehicles speed*/
        facPullDrvPrgEffMod = ip_U8_S16((uint8)0, facPullDrvPrgEffMod_tempFac, facPullDrvPrgEffMod_tempLo, facPullDrvPrgEffMod_tempHi);
    }

    /* efficiency-mode factor */
    AccPed_facPullDrvPrgEffMod_mp = facPullDrvPrgEffMod;

    /* multiply the efficiency factor to the earlier calculated pull torque demand */
    trqDesPull = SrvB_MulDiv16(trqDesPull, facPullDrvPrgEffMod, FACT_RES_REV_LOW);
}
#endif

#if (SPRT_SY == 1 && VEHM_TQTRANENA_SC == 0)
{
    sint16 facPullDrvPrg = FACTLOW_ONE;
    sint16 facPullDrvPrg_temp = FACTLOW_ONE;
    #if (SPRTEXTD_SY>0)
    sint16 facPullDrvPrg_temp1 = FACTLOW_ONE;
    #endif



        /* choose the factor over the SportMode map */
		if(DrvPrgSwt_bSprtPlus!= FALSE)
		{
			facPullDrvPrg_temp=SrvX_IpoMapS16S16(nEng,
                                          ratioAPP,
                                          AccPed_facDrvPrgSptPlusMode_MAP);
		}
		else 
		{
			facPullDrvPrg_temp = SrvX_IpoMapS16S16(nEng,
                                          ratioAPP,
                                          AccPed_facDrvPrgSptMode_MAP);
		}
		
		
#if (SPRTEXTD_SY == 0)
	if(DrvPrgSwt_bSprtPlus!= FALSE)
	{
		facPullDrvPrg = facPullDrvPrg_temp;
	}
    else if(DrvPrgSwt_bSprt != FALSE)
    {
        facPullDrvPrg = facPullDrvPrg_temp;
    }
    /* normal drive mode, without any DrvPrg intervention */
    else
    {
        facPullDrvPrg = FACTLOW_ONE;
    }

#else

    if((DrvPrgSwt_bSprt != FALSE)||(DrvPrgSwt_bSprtPlus!= FALSE))
    {
        /* Charisma mode is active */
        if(DrvPrgSwt_bSprtFast == FALSE)
        {
            tiRmp = SrvX_IpoCurveS16(Tra_numGear, AccPed_tiRmpSlwNeutrSprt_CUR);
        }
        else
        {
            tiRmp = SrvX_IpoCurveS16(Tra_numGear, AccPed_tiRmpFstNeutrSprt_CUR);
        }
    }
    else
    {
        /* Charisma mode is inactive */
        if(DrvPrgSwt_bSprtFast == FALSE)
        {
            tiRmp = SrvX_IpoCurveS16(Tra_numGear, AccPed_tiRmpSlwSprtNeutr_CUR);
        }
        else
        {
            tiRmp = SrvX_IpoCurveS16(Tra_numGear, AccPed_tiRmpFstSprtNeutr_CUR);
        }
    }
    /* Do the normalisation for matching the umershnung for Integrator */
    T1Rec = SrvB_Div32(CONV_T1_16_2_TO_1_T1_32, tiRmp);
    /* Setting the Min/Max parameter for the Integrator */
    SrvX_IntLimSetParam(&facIpoSprt_s, FACTLOW_ZERO, FACTLOW_ONE);
    /* Integrator */
    if((DrvPrgSwt_bSprt != FALSE)||(DrvPrgSwt_bSprtPlus!= FALSE))
    {
        /* Charisma mode is active */
        facIpoSprt = SrvX_IntLimS16(FACTLOW_MINUSONE, &IntState_facIpoSprt, &facIpoSprt_s, T1Rec, (sint32) DT);
    }
    else
    {
        /* Charisma mode is inactive */
        facIpoSprt = SrvX_IntLimS16(FACTLOW_ONE, &IntState_facIpoSprt, &facIpoSprt_s, T1Rec, (sint32) DT);
    }
    facPullDrvPrg_temp1 = SrvB_Sub16(FACTLOW_ONE, facIpoSprt);

    facPullDrvPrg_temp = SrvB_MulDiv16(facPullDrvPrg_temp1, facPullDrvPrg_temp, FACT_RES_REV_LOW);

    facPullDrvPrg_temp1 = SrvB_MulDiv16(facIpoSprt, FACTLOW_ONE, FACT_RES_REV_LOW);

    facPullDrvPrg = SrvB_Add16(facPullDrvPrg_temp, facPullDrvPrg_temp1);

#endif

    /* the final Carisma factor */
    AccPed_facPullDrvPrg_mp = facPullDrvPrg;

    /* multiply the Carisma factor to the earlier calculated pull torque demand */
    trqDesPull = SrvB_MulDiv16(trqDesPull, facPullDrvPrg, FACT_RES_REV_LOW);
}
#endif
    AccPed_trqDesEngStrt_mp = trqDesPull;
	
	
	
#if (VEHM_TQTRANENA_SC > 0)
	/* Set the ramp status Off stating of the prog*/
	AccPed_flgRampActv = FALSE;
	stSwitchOffCond = ZERO;
	nrDrvModActv = SrvX_IpoCurveU8(SwSVW_nrDrvModActv, Accped_nrDrvModActv_CUR);
	
		/* calculate the target value from MAP base on MAP selected*/
	if(nrDrvModActv > FIVE)
	{
		nrDrvModActv = ZERO;		
	}
	if(nrDrvModActv == ZERO)
	{
		trqModTgt= trqDesPull;		
	}
	/* calculate the target value from AccPed_trqSprt_MAP*/
	else if((nrDrvModActv == ONE) ||(nrDrvModActv == FIVE) )
	{
		trqModTgt=SrvX_IpoMapS16S16(Epm_nEng
								,ratioAPP
								,AccPed_trqSprt_MAP
								);
	}
	/* calculate the target value from AccPed_trqEco_MAP*/
	else if((nrDrvModActv == TWO))
	{
		trqModTgt=SrvX_IpoMapS16S16(Epm_nEng
								,ratioAPP
								,AccPed_trqEco_MAP
								);
	}
	/* calculate the target value from AccPed_trqOffroad_MAP*/
	else if((nrDrvModActv == THREE)||(nrDrvModActv == FOUR) )
	{
		trqModTgt=SrvX_IpoMapS16S16(Epm_nEng
								,ratioAPP
								,AccPed_trqOffroad_MAP
								);
	}
	/*for warnning Removal*/ 
	else
	{
	}
	
    /* slop reach target set 0th bit of stSwitchOffCond*/
	if(Rmptgtrchd == TRUE)
	{
		SrvB_SetBit(stSwitchOffCond, ZERO);  

	}
	if(((SrvB_Sub_S32S32_S16(trqModTgt,trqModTgtOld)) < ZERO) && (trqModTgt >= trqTgtOut))
	{
		SrvB_SetBit(stSwitchOffCond, ONE);
	}	
	if(((SrvB_Sub_S32S32_S16(trqModTgt,trqModTgtOld)) > ZERO) && (trqModTgt <= trqTgtOut))
	{
		SrvB_SetBit(stSwitchOffCond, TWO);
	}	
	if(trqModTgt <= AccPed_trqZero_C)
	{
		SrvB_SetBit(stSwitchOffCond, THREE);
	}	
	if(AccPed_rAPP >= AccPed_rAPPMax_C)
	{
	    SrvB_SetBit(stSwitchOffCond, FOUR);
	}	
	if(AccPed_rAPP <= AccPed_rAPPZero_C)
	{
	    SrvB_SetBit(stSwitchOffCond, FIVE);
	}	
	if(APP_stKD == TRUE)
	{
	    SrvB_SetBit(stSwitchOffCond, SIX);
	}
	Rmptgtrchd=ZERO;
	/* check the FF status set or Reset*/
		
	 RSFF_reset=(((AccPed_stResetRamp_C) & (stSwitchOffCond)) > ZERO);
	 RSFF_set = ((SwSVW_flgRampTransActv)&&(nrDrvModActv!= nrDRvModActvOld)&&(trqTgtOut!=trqModTgt));
	 RSFF_Out = SrvB_RSFF_B(RSFF_reset,RSFF_set,&RSFF_State);
	 if((RSFF_Out== TRUE) &&(nrDrvModActv!= nrDRvModActvOld))
	{
		trqModTgtOld=trqTgtOut;
		nrDRvModActvOld=nrDrvModActv;
		Sub_newoldtrq=SrvB_Sub_S32S32_S16(trqModTgt,trqModTgtOld);
		Ramp_stdivcheck =SrvB_Mul_S32S32_S32(AccPed_trqStepFacInit_C,FACT_RES_REV);
		facComp=SrvB_Div_S32S32_S16(Ramp_stdivcheck,Sub_newoldtrq);
		facComp=SrvB_Abs32(facComp);
		facComp = SrvB_Min_S32(facComp,FACT_ONE);
		SrvX_RampSetState(&facModTrq_stat,facComp);		
	}
	if (RSFF_Out != TRUE)
	{
	 /* Take backup for Target ,Drive Mode and set current out put*/
		trqTgtOut=trqModTgt;
		nrDRvModActvOld=nrDrvModActv;
		trqModTgtOld=trqModTgt;
	}
	else
	{
		AccPed_flgRampActv = TRUE;
		Sub_newoldtrq = SrvB_Sub_S32S32_S16(trqModTgt,trqModTgtOld );
	    if( Sub_newoldtrq < ZERO)
		{
			facrmpslop_neg =(AccPed_dtrqRampNeg_C)*65536/1000;
			Div_facrmpslop =(sint32)SrvB_Div_S32S32_S16(facrmpslop_neg, Sub_newoldtrq);
		}
		else 
		{
			facrmpslop_pos =(AccPed_dtrqRampPos_C )*65536/1000;
			Div_facrmpslop=(sint32)SrvB_Div_S32S32_S16(facrmpslop_pos,Sub_newoldtrq);
		}
		Div_facrmpslop =SrvB_Mul_S32S32_S32(Div_facrmpslop,FACT_RES_REV);		
		AccPed_FacRmp.SlopePos =(sint32) SrvB_Abs32(Div_facrmpslop);
		AccPed_FacRmp.SlopeNeg = ZERO;
		facModTrq = (sint16)SrvX_Ramp(FACT_ONE,&facModTrq_stat,&AccPed_DrvDemDes_FacRampDir,&AccPed_FacRmp,DT);
		AccPed_facRmpOut_mp = facModTrq;
		if(facModTrq >= FACT_ONE)
		{
			Rmptgtrchd = TRUE;	
		}		
		if(Rmptgtrchd == TRUE)
		{
			nrDRvModActvOld=nrDrvModActv;
			trqModTgtOld=trqModTgt;
			trqTgtOut=trqModTgt;
		}
		else
		{
			Sub_newoldtrq =SrvB_MulDiv_S32S32S32_S16(Sub_newoldtrq,facModTrq,FACT_RES_REV);
			trqTgtOut =SrvB_Add_S32S32_S16(trqModTgtOld,Sub_newoldtrq);

		}
	}
	
	 trqDesPull=trqTgtOut;
#endif

    /* activation of functionality */
    if (AccPed_swtStrtEna_C != 0)
    {
        /* function should start running when starter is activ */
        if (Strt_stStaActv)
        {
            stStrtActv = TRUE;
        }
        /* stop function if either calculated value is equal new value or */
        /* start end and calculated value is equal new value */
        if (trqDesPull == trqDesEngCnv)
        {
            stStrtActv = FALSE;
        }
        /* run only when activ */
        if (stStrtActv)
        {
            /* limit torque to 0 if either engine speed is lower threshold or */
            /* start end not reached */
            nMap = SrvX_IpoCurveS16( APP_r,AccPed_nStrtThd_CUR);
            if (Epm_nEng <= nMap)
            {
                trqDesEngCnv = 0;
                /* initialize ramp state to 0 */
                SrvX_RampSetState(&AccPed_DrvDemDes_RampState, 0);
                /* set RampDir to End, to stop the last finished ramping */
                AccPed_DrvDemDes_RampDir = RAMP_END;
            }
            /* engine speed higher then threshold or start end reached */
            else
            {
                /* stop if acceleration pedal is lower then threshold */
                if (APP_r <= AccPed_rStrtThd_C)
                {
                    trqDesEngCnv = trqDesPull;
                    stStrtActv = FALSE;
                }
                /* ramp to calculated value if acceleration pedal is over threshold */
                else
                {
				    /* correct converion NmPerSec to RmpTrq */
					AccPed_dtrqStrt.SlopePos = ((sint32)SrvX_IpoCurveS16( APP_r,AccPed_dtrqStrtPos_CUR))*65536/1000;
					AccPed_dtrqStrt.SlopeNeg = ((sint32)AccPed_dtrqStrtNeg_C)*65536/1000;
                    /* start ramping */
                    trqDesEngCnv = (sint16)SrvX_Ramp(trqDesPull,
                                       &AccPed_DrvDemDes_RampState,
                                       &AccPed_DrvDemDes_RampDir,
                                       &AccPed_dtrqStrt,
                                       DT);
                }
            }
            trqDesPull = trqDesEngCnv;
        }
    }

    /* Neuer Messpunkt */
    AccPed_trqDesEngConvent_mp = trqDesPull;

    return(trqDesPull);
}
#endif
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END


/*
 *********************************************************************
 * Inline function PullMastershift
 *********************************************************************
 */
#if(MSTSHFT_SY == 1)
__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
LOCAL_INLINE sint32 AccPed_DrvDemDes_PullMastershift_inl(sint16 ratioAPP)
{
    #if(COVMD_INHOUSE_SC == 0)
    sint32 trqMS_temp;   /* PullMastershift Torque */

    trqMS_temp = ((sint32)(SrvX_IpoMapS16S16(GlbDa_vX, ratioAPP, AccPed_trqPrp_MAP)) << TRQPRP_NRM);

    AccPed_trqDesMS_mp = trqMS_temp;

    return (trqMS_temp);
	#endif
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
#endif
/*
 *********************************************************************
 * Inline function SwitchMSConv
 *********************************************************************
 */
#if(MSTSHFT_SY == 1)
__PRAGMA_USE__CODE__vehmot__NormalSpeed__START
LOCAL_INLINE sint32 AccPed_DrvDemDes_SwitchMSConv_inl(sint32 trqConventional, sint32 trqMS)
{
#if(COVMD_INHOUSE_SC == 0)
    if (AccPed_stMS)
    {
        return(trqMS);
    }
    else
    {
        return(trqConventional);
    }
#endif
}
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
#endif


#if(ACCPED_OVRRUNRMP_SY == 1)

    /*
     *********************************************************************
     * Inline function OvrRunCurve
     *********************************************************************
     */

    __PRAGMA_USE__CODE__vehmot__NormalSpeed__START
	#if(COVMD_INHOUSE_SC == 0)
    LOCAL_INLINE sint32 AccPed_DrvDemDes_OvrRunCurve_inl(sint16 ratioAPP, sint32 DragTorque,
                                                                        sint32 trqDesCompWhl)
    {
	    bool   bOvrRun;
        sint16 ratio;
        sint16 facCompAcsRmp;
        sint32 trqMinDesbuffer1;
        sint32 trqMinDesbuffer2;
	  #if(PTLHC_SY  > 0)
        sint32 trqLosTemp;
        sint32 trqLosDiff;
	  #endif
        sint32 trqOvrRunTrq_temp;

    #if(MSTSHFT_SY == 1)
        /* Choose spdgov torque */
        if(AccPed_stMS)
        {
            trqMinDesbuffer1 = SrvB_Add32(DragTorque, PT_trqSpdGovLtd);
        }
        else
        {
            trqMinDesbuffer1 = DragTorque;
        }
    #else
            trqMinDesbuffer1 = DragTorque;
    #endif

        trqMinDesbuffer2 = SrvB_Add32(trqMinDesbuffer1, trqDesCompWhl);

    #if(PTLHC_SY  > 0)
        trqLosDiff = SrvB_Sub32((sint32)TRQPRPHIGH_ZERO,trqMinDesbuffer2);
        trqLosTemp = SrvB_Max_S32(trqLosDiff, TRQPRPHIGH_ZERO);
        AccPed_trqLosFrc = (sint16)SrvB_MulDiv32( trqLosTemp,
                                  (sint32)TRANS_R_RES_REV, (sint32)AccPed_rTrq);
    #endif

        ratio = SrvB_Sub16(ratioAPP, AccPed_rZero_C);
        ratio = SrvB_MulDiv16(ratio, FACT_RES_REV, SrvB_Sub16(AccPed_rThresPrp_C, AccPed_rZero_C));

        /* Determine status of overrun ramp */
        bOvrRun = (AccPed_rThresPrp_C > AccPed_rZero_C);
        VehMot_stAccPedOvrRun = bOvrRun;

        /* limiting the ratio value between 0.0 and 1.0 */
        facCompAcsRmp = SrvB_RangeLimiter_S16(ratio,(sint16)FACT_ZERO, (sint16)FACT_ONE);

        if(bOvrRun)
        {
            trqOvrRunTrq_temp = SrvB_MulDiv32( trqMinDesbuffer2,
                                               facCompAcsRmp,
                                               FACT_RES_REV
                                             );

            /*update factor to measurement point    */
            AccPed_facCompFrc = facCompAcsRmp;
        }
        else
        {
            /* trqMinDesbuffer2 * 0!! / FACT_RES_REV = 0 !! */
            trqOvrRunTrq_temp =  TRQ_ZERO ;

            /*update factor to measurement point    */
            AccPed_facCompFrc = FACT_ZERO;
        }

        AccPed_trqDesOvrRunRmpOut_mp = trqOvrRunTrq_temp;

        return(trqOvrRunTrq_temp);

    }
	#endif
__PRAGMA_USE__CODE__vehmot__NormalSpeed__END
#endif

#endif
    /* _ACCPED_DRVDEMDES_INL_H */
