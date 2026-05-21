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
#include "engecu_eng2_inf.h"
#include "engecu_eng2_priv.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__comcil__10ms__RAM__x8__START
static uint8 ctTask_u8;
__PRAGMA_USE__comcil__10ms__RAM__x8__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng2_Proc_ini
 * Function description : Init process.
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng2_Proc_ini(void)
{
    initValueRAM( 0          , &ctTask_u8 );                  /* task counter */
    initValueRAM( 0          , &Com_ENG2MuxCode );            /* init mux code */
    initValueRAM(FALSE       , &Com_stOBDII );                /* init OBDII freeze frame status */
    Com_ENG2MuxInfo  = Com_dCANVer; /* init mux info for mux code 0 */
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng2_Proc
 * Function description : -
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        none                 -
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Eng2_Proc(void)
{
    /* check if ENG2 frame is enabled */
    if (ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_ENG2_BP))
    {
        /* get mux code */
        Com_ENG2MuxCode = EngECU_Eng2_GetMuxCode_inl();

        /* get mux info */
        Com_ENG2MuxInfo = EngECU_Eng2_GetMuxInfo_inl();

        /* get the status of OBDII Freeze Frame */
        Com_stOBDII = EngECU_Eng2_GetOBDII_inl();
    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng2_GetMuxCode_inl
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        Com_ctENG2MuxCode    old ENG2 multiplex code
 *
 * Return value         : Name                 Description
 *                        ctENG2MuxCode        new ENG2 multiplex code
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng2_GetMuxCode_inl(void)
{
    uint8 ctENG2MuxCode;

    /* get old mux code */
    ctENG2MuxCode = Com_ENG2MuxCode;

    /* increment task counter */
    ctTask_u8 ++;


    if ( !(ctTask_u8 % Com_ctENG2Mux_C) )
    {
        /* reset task counter */
        ctTask_u8 = 0;

        /* increment and limit to 3 */
        ctENG2MuxCode ++;
        ctENG2MuxCode &= 0x03;
    }

    return (ctENG2MuxCode);
}

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng2_GetMuxInfo_inl
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        Com_ENG2MuxCode      ENG2 multiplex code
 *
 * Return value         : Name                 Description
 *                        muxInfo              ENG2 multiplex info for current mux code
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng2_GetMuxInfo_inl(void)
{
    sint16 muxInfo3;
    uint8  muxInfo;

    switch (Com_ENG2MuxCode)
    {
        /* CAN code */
        case ENGECU_ENG2_MUXCODE_CAN:
            muxInfo = Com_dCANVer;
            break;

        /* engine code */
        case ENGECU_ENG2_MUXCODE_ENG:
            muxInfo = Com_dEngCod_C;
            break;

        /* gearbox code */
        case ENGECU_ENG2_MUXCODE_GEARBX:
            muxInfo = Com_dGbxCod_C;
            break;

        /* maximum torque */
        case ENGECU_ENG2_MUXCODE_MAXTRQ:

            if (Com_stDblTrq != FALSE)
            {
                muxInfo3 = SrvB_Div16(Com_trqMaxNorm_C , 2 );
            }
            else
            {
                muxInfo3 = Com_trqMaxNorm_C;
            }

            muxInfo = Frm_PhyConvINT2CAN(muxInfo3,
                                         Com_ConvTrqAbs.rSlp_C,
                                         Com_ConvTrqAbs.trqOfs_C,
                                         FACT1_RES_REV,
                                         TRQ_RES_REV);
            break;

        default:
            muxInfo = 0;
            break;
    }

    return (muxInfo);
}

/*
 ***************************************************************************************************
 * EngECU_Eng2_GetOBDII_inl
 * This function evaluates the Status of Diagnostic Fault Event Storage for OBD2 to be sent over CAN
 * ( No of entries visible in Mode 3 )
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  TRUE if Number of occupied DFES Entries for OBD2 is > 0.
 * \retval  FALSE if Number of occupied DFES Entries for OBD2 is = 0.
 * \seealso DFES_ctOBD
 ***************************************************************************************************
 */

static inline uint8 EngECU_Eng2_GetOBDII_inl(void)
{
    /* NOTE:
     *      DFES_ctEntry is used because the DFES_SetFltVisibility() did cause the filter to
     *      be set every 10-20ms which is definitely a bad thing when it comes to read the DFES
     *      with a diagnosis tester.
     */
    return ( (uint8)(DFES_ctOBD > 0) );
}


