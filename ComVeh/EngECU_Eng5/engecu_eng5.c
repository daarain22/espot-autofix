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
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "engecu_eng5_inf.h"
#include "engecu_eng5_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__comcil__20ms__RAM__x8__START
static uint8    ctTask_u8;            /* Task Counter */
static bool     stHotWrnHys;          /* State Variable for hot-lamp pre-warning Hystersis */

__PRAGMA_USE__comcil__20ms__RAM__x8__END
/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_Proc_ini
 * Function description : Init process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_ENG5MuxInfo      Mux information
 *                        Com_ENG5MuxCode      Mux Code
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng5_Proc_ini(void)
{
    /* init static varibles */
    initValueRAM(0, &ctTask_u8);        /* initialise task counter */
    initValueRAM(FALSE, &stHotWrnHys);  /* initialise hot-lamp pre-warning hystersis */

    /* init send messages */
    initValueRAM(0, &Com_ENG5MuxCode);  /* init mux code */
    initValueRAM(0, &Com_ENG5MuxInfo);  /* init mux info to zero */

    initValueRAM(0, &Com_stEngTxt);     /* init engine text bits */

}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_Proc
 * Function description : -
 *
 * Input messages       : Name                    Description
 *                        none                        -
 *
 * Output messages      : Name                    Description
 *                        Com_ENG5MuxCode         mux code
 *                        Com_ENG5MuxInfo         mux info
 *                        Com_stEngTxt            Motor Text Bits
 *
 * Return value         : Name                    Description
 *                        void                        -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Eng5_Proc(void)
{

    /* check if ENG5 frame is enabled */
    if ( EngECU_Eng5_IsFrmEna_inl() )
    {
        /* get mux code */
        Com_ENG5MuxCode = EngECU_Eng5_GetMuxCode_inl();

        /* get mux info */
        Com_ENG5MuxInfo = EngECU_Eng5_GetMuxInfo_inl();
    }

    /* get Motor Text Bits */
    Com_stEngTxt = EngECU_Eng5_EngTxt_inl();
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_IsFrmEna_inl
 * Function description : Checks if ENG5 frame is enabled.
 *
 * Input messages       : Name                    Description
 *                        Com_stFrmTxEna          bit mask of enabled TX messages
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        bool                    TRUE if ENG5 frame is enabled, FALSE otherwise
 ***************************************************************************************************
 */

static inline bool EngECU_Eng5_IsFrmEna_inl(void)
{
    return ComCIL_GetFrmEna(Com_stFrmTxEna, COM_TXFRM_ENG5_BP);
}

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_GetMuxCode_inl
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        Com_ctENG5MuxCode    old ENG5 multiplex code
 *
 * Return value         : Name                 Description
 *                        ctENG5MuxCode        new ENG5 multiplex code
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng5_GetMuxCode_inl(void)
{
    uint8 ctENG5MuxCode;

    /* get old mux code */
    ctENG5MuxCode = Com_ENG5MuxCode;

    /* increment task counter */
    ctTask_u8 ++;


    if ( (ctTask_u8 % Com_ctENG5Mux_C) == 0 )
    {
        /* reset task counter */
        ctTask_u8 = 0;

        /* increment and limit to 3 */
        ctENG5MuxCode ++;
        ctENG5MuxCode &= 0x03;
    }

    return (ctENG5MuxCode);
}

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_GetMuxInfo_inl
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        Com_ENG5MuxCode      ENG5 multiplex code
 *
 * Return value         : Name                 Description
 *                        muxInfo              ENG5 multiplex info for current mux code
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng5_GetMuxInfo_inl(void)
{
    uint16 muxInfo0;
    uint8  muxInfo;
    muxInfo = 0;

    switch (Com_ENG5MuxCode)
    {
        /* Maximum torque */
        case ENGECU_ENG5_MUXCODE_MAXTRQ:
        {
            /* Normvalue of max. torque doubled, depending on message Com_stDblTrq */
            if (Com_stDblTrq != FALSE)
            {
                muxInfo0 = (uint16)SrvB_Div16((sint32)Com_trqENG5MuxInfo0_C , 2 );
            }
            else
            {
                muxInfo0 = (uint16)Com_trqENG5MuxInfo0_C;
            }

            muxInfo = (uint8)Frm_PhyConvINT2CAN((sint32)muxInfo0,
                                                Com_ConvTrqAbs.rSlp_C,
                                                Com_ConvTrqAbs.trqOfs_C,
                                                FACT1_RES_REV,
                                                TRQ_RES_REV);
            break;
        }
        /* Speed at max. torque*/
        case ENGECU_ENG5_MUXCODE_NMAX:
        {
            muxInfo = (uint8)Frm_PhyConvINT2CAN((sint32)Com_nENG5MuxInfo1_C,
                                                Frm_0x01_cs32,
                                                Frm_0x00_cs32,
                                                FACT1_RES_REV,
                                                COM_FACT1_EPM_N_RES_REV_100);
            break;
        }

        /* number of cylinders */
        case ENGECU_ENG5_MUXCODE_CYL:
        {
            SrvB_SetBitField (muxInfo, 0, 4, Com_numCyl);
            SrvB_PutBit (muxInfo, 4, Com_dAirIndSys_C);
            SrvB_PutBit (muxInfo, 5, (Com_dEngTyp_C ^ 0x1));
            break;
        }

        /* maximum torque */
        case ENGECU_ENG5_MUXCODE_CONS:
        {
            /* for PQ24 send normed fuel consumption */
            if ( COM_CANVER_SEL(COM_STCANVER_PQ24) )
            {
                muxInfo = (uint8)Frm_PhyConvINT2CAN((sint32)Com_volNrmConsCyl_C,
                                                    Com_ConvVolCons.rSlp_C,
                                                    Com_ConvVolCons.volOfs_C,
                                                    FACT1_RES_REV,
                                                    VOLCYL_RES_REV);
            }
            /* for all other CAN data dictionaries send exhaust type */
            else
            {
                muxInfo = Com_dExhTyp_C;
                /* Check if the engine type is Diesel */
                #if (CMBTYP_SY == CMBTYP_DS)
                SrvB_PutBit (muxInfo, 2, SrvB_GetBit(PFlt_swtActv, 0));
                SrvB_PutBit (muxInfo, 5, CoEOM_CmpSt(CoEOM_stOpModeAct, Com_stPFltRgnActvMsk_C));
                #endif

                /* for minimum trip conditions */
                SrvB_PutBit (muxInfo, 4, Com_stOBDMinTrp);
                SrvB_PutBit (muxInfo, 3, SrvB_GetBit(Com_stCycl, COM_STCYCL_EVAP_BP));
            }
            break;
        }
        default:
        {
            muxInfo = 0;
            break;
        }
    }

    return (muxInfo);
}

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng5_EngTxt_inl
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        DFES_stErrLamp       message for lamp conditions
 *                        PFltRgn_stTxtMsg
 *
 * Return value         : Name                 Description
 *                        stEngTxt             Motor text status
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng5_EngTxt_inl(void)
{
    uint8 stEngTxt = 0;


    /* Status Engine-Error */
    SrvB_PutBit(stEngTxt, COM_ENGTXT_ENGERR_BP,
                SrvB_TstBitInMask(DFES_stErrLamp, ENGECU_SVS_MSK));

    /* Check if the engine type is Diesel */
    #if (CMBTYP_SY == CMBTYP_DS)

    /* textbit for particulate filter*/
    SrvB_PutBit(stEngTxt, COM_ENGTXT_PFLTRGNDEM_BP,
                SrvB_GetBit(PFltRgn_stTxtMsg, PFLTRGN_TXTMSG_BP ));
    #endif

    /* Status FuelSystem-Error */
    SrvB_PutBit(stEngTxt, COM_ENGTXT_FUELSYSERR_BP,
                !DSM_GetDscPermission(FId_ComFuelSysErr));

    return (stEngTxt);
}

