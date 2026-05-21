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
#include "engecu_eng7_inf.h"
#include "engecu_eng7_priv.h"

/*
 ***************************************************************************************************
 * Local Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Local Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__comcil__20ms__RAM__x16__START
static sint16  nEng_old;
__PRAGMA_USE__comcil__20ms__RAM__x16__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng7_Proc
 * Function description :
 *
 * Input messages       : Name                 Description
 *                        Com_stNIdlExs        Desired idle engine speed at max-value for
 *                                             load management
 *                        Com_stWaHtStg        Status of glow plug
 *                        Com_nEngDiff         Engine speed gradient
 *                        Com_stNEngDiffSgn    Sign of engine speed gradient
 *
 * Output messages      : Name                 Description
 *                        none                 -
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Eng7_Proc_ini(void)
{
    /* initialize messages */
    Com_stNIdlExs = 0;
    Com_stWaHtStg = 0;
    Com_nEngDiff = 0;
    Com_stNEngDiffSgn = 0;

    /* initialize static variables */
    nEng_old = Epm_nEng;
}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng7_Proc
 * Function description : Implementation for the messages which will be sent in ENG7 Frame
 *
 * Input messages       : Name                 Description
 *                        none                 -
 *
 * Output messages      : Name                 Description
 *                        Com_stNIdlExs        Desired idle engine speed at max-value for
 *                                             load management
 *                        Com_stWaHtStg        Status of glow plug
 *
 * Return value         : Name                 Description
 *                        void                 -
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_Eng7_Proc(void)
{
    /* check if ENG7 frame is enabled */
    if ( EngECU_Eng7_IsFrmEna_inl() )
    {
        /* get desired idle engine speed at max-value for load management */
        Com_stNIdlExs = EngECU_Eng7_stNIdlExs_inl();

        /* get heater status */
        Com_stWaHtStg = EngECU_Eng7_WaHtEl_inl();

        /* get engine speed gradient and sign of engine speed gradient */
        EngECU_Eng7_nEngDiff_inl();

    }
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng7_IsFrmEna_inl
 * Function description : Checks if ENG7 frame is enabled.
 *
 * Input messages       : Name                    Description
 *                        Com_stFrmTxEna          bit mask of enabled TX messages
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        bool                    TRUE if ENG7 frame is enabled, FALSE otherwise
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline bool EngECU_Eng7_IsFrmEna_inl(void)
{
    return ComCIL_GetFrmEna(Com_stFrmTxEna, COM_TXFRM_ENG7_BP);
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng7_stNIdlExs_inl
 * Function description : Status of desired idle engine speed at max-value for load management to
 *                        be sent over CAN.
 *
 * Input messages       : Name                    Description
 *                        HLSDem_nSetPLo          Idle speed
 *                        ESS_nMin                Increased idle speed
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        bool                    status of desired idle engine speed at max-value
 *                                                for load management
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline bool EngECU_Eng7_stNIdlExs_inl(void)
{
    /* Check if HLSDem_nSetPLo is greater or equal to ESS_nMin */
    return (HLSDem_nSetPLo >= ESS_nMin);

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_Eng7_WaHtEl_inl
 *
 * This function updates the status of different power stages in message Com_stWaHtStg.
 * The information of Heating element power stages are taken from the message WaHtEl_st.
 * WaHtEl_st[0] = 0 => Power stage 1 switched off.
 * WaHtEl_st[1] = 0 => Power stage 2 switched off.
 * Percent of powerstage		Com_stWaHtStg.2		Com_stWaHtStg.1		Com_stWaHtStg.0
 *  100%  							   0				   0					0
 *   66%  							   0				   0					1
 *   33%  							   0				   1					1
 *    0%  							   1				   1					1
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Status of different power stages to be sent over CAN.
 * \seealso SrvB_PutBit
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline uint8 EngECU_Eng7_WaHtEl_inl(void)
{
    uint8 stWaHtEl = 0;

    #if (WAHT_SY != 0)
    /* Write status of Power stage 1 and Power stage 2 to Com_stWaHtStg (bit 5,6,7 of ENG7 frame)*/
    SrvB_PutBit( stWaHtEl, 0, (!(WaHtEl_st[0] && WaHtEl_st[1])) );

    SrvB_PutBit( stWaHtEl, 1, (!(WaHtEl_st[1])) );

    SrvB_PutBit( stWaHtEl, 2, ((!(WaHtEl_st[0])) && (!(WaHtEl_st[1]))) );
    #endif
    /* Return the status of different power stages */
    return (stWaHtEl);

}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Eng7_nEngDiff_inl
 * Function description : Calculation of engine speed gradient and sign of engine speed gradient.
 *
 * Input messages       : Name                    Description
 *                        Epm_nEng                engine speed
 *
 *
 * Output messages      : Name                    Description
 *                        Com_nEngDiff            engine speed gradient
 *                        Com_stNEngDiffSgn        sign of engine speed gradient
 *
 * Return value         : Name                    Description
 *                        none                    -
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__comcil__NormalSpeed__START

inline void EngECU_Eng7_nEngDiff_inl(void)
{
    sint16 nEngDiff;
    bool   stNEngDiffSgn;

    /* Calculate the difference of new and old engine speed */
    nEngDiff = SrvB_Abs8(Epm_nEng - nEng_old);

    /* Calculate the engine speed gradient */
    nEngDiff = SrvB_Limit(nEngDiff, COM_NENGDIFFMIN, COM_NENGDIFFMAX);

    /* Calculate the sign of engine speed gradient */
    stNEngDiffSgn = Epm_nEng < nEng_old;

    /* Write new to old engine speed */
    nEng_old = Epm_nEng;

    /* Return engine speed gradient and sign of engine speed gradient */
    Com_nEngDiff = nEngDiff;
    Com_stNEngDiffSgn = stNEngDiffSgn;
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END



