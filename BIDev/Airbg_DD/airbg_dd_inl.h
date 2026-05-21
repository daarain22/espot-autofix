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
 
 

#ifndef _AIRBG_DD_INL_H                           /* protect multiple includes              */
#define _AIRBG_DD_INL_H                           /* obsolete when consolidation is ready   */

/**
 ***************************************************************************************************
 * \compdesc
 *                      Inline header file for atomic component Airbg_DD
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */

#if (AIRBG_DD_INLINE_ENABLE != 0)
  #define AIRBG_DD_INLINE LOCAL_INLINE      /* inline implementation for comp<x> on   */
#else
  #define AIRBG_DD_INLINE                         /* inline implementation for comp<x> off  */
#endif

/*
 ***************************************************************************************************
 * Static variables
 ***************************************************************************************************
*/
__PRAGMA_USE__vehdev__20ms__RAM__s32__START

static SrvX_DebounceState_t stAirbgCrshDet;    /* Debounce struct for Airbag crash status         */
static SrvX_DebounceState_t stAirbgCrCtlDisbl; /* Debounce struct for Airbag CrCtl Shutoff        */

__PRAGMA_USE__vehdev__20ms__RAM__s32__END

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
*/
 AIRBG_DD_INLINE void  AirBg_DDVar_Ini(void);
 AIRBG_DD_INLINE uint8 Airbg_DDInit_m(void);
 AIRBG_DD_INLINE uint8 Airbg_DDGet_st(void);
 AIRBG_DD_INLINE bool  Airbg_DDGet_stCrshDet(uint8 *stAirbgCrCtl);

/**
 ***************************************************************************************************
 * AirBg_DDVar_Ini.
 *
 * Initiallisation function for VD variant
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso None
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__vehdev__LowSpeed__START

AIRBG_DD_INLINE void  AirBg_DDVar_Ini(void)
{
    /* Initialise debounce structure */
    SrvX_DebounceInit(&stAirbgCrshDet, FALSE, FALSE);
    SrvX_DebounceInit(&stAirbgCrCtlDisbl, FALSE, FALSE);
}

__PRAGMA_USE__CODE__vehdev__LowSpeed__END

/**
 ***************************************************************************************************
 * Airbg_DDInit_m.
 *
 * This function initialises the raw Airbag value
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  AIRBG_NO_CRASH_BMSK
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehdev__LowSpeed__START

AIRBG_DD_INLINE uint8 Airbg_DDInit_m(void)
{
    /* initialisation of crash detection message */

    /* return No crash detected */
    return(AIRBG_NO_CRASH_BMSK);
}

__PRAGMA_USE__CODE__vehdev__LowSpeed__END

/**
 ***************************************************************************************************
 * Airbg_DDGet_st.
 *
 * This function retuns the crash detection status
 *
 * \param   void
 * \arg     None
 * \return  uint8
 * \retval  Crash Detected information
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehdev__NormalSpeed__START

AIRBG_DD_INLINE uint8 Airbg_DDGet_st(void)
{
    if(DSM_GetDscPermission(FId_AirbgFrmErr))
    {
        /* If the FId_AirbgFrmErr is not inhibited, return the COM message, Com_stAirBg to VD */
        return (uint8)Com_stAirBg;
    }
    else
    {
        /* If the FId, FId_AirbgFrmErr is inhibited, return no crash detected (0) to VD */
        return(AIRBG_NO_CRASH_BMSK);
    }
}

__PRAGMA_USE__CODE__vehdev__NormalSpeed__END

/**
 ***************************************************************************************************
 * Airbg_DDGet_stCrshDet.
 *
 * This function retuns the sure-crash detection status
 *
 * \param   void
 * \arg     None
 * \return  bool
 * \retval  Sure-Crash Detection information
 * \seealso None
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehdev__NormalSpeed__START

AIRBG_DD_INLINE bool Airbg_DDGet_stCrshDet(uint8 *stAirbgCrCtl)
{
    bool stCrshSus;            /* Local variable - Crash-suspect status */
    bool stCrCtlDisbl;         /* Local Variable for Cruise Control shutoff */

    if(DSM_GetDscPermission(FId_AirbgFrmErr))
    {
        /* NO problem with CAN => Process the crash intensity from CAN */
        
        /* Check if the crash intensity from COM exceeds a threshold */
        stCrshSus = (bool)(Com_stCrshIntsty >= Airbg_stCrshIntstyFCO_C);
        /* Debounce the crash-suspect information to report a sure-crash */
        Airbg_stCrshDet_mp = SrvX_Debounce( stCrshSus, &stAirbgCrshDet, &Airbg_CrshDetDeb, DT);
        /* Debounce the crash-suspect information for cruise control shutoff */
        stCrCtlDisbl = (bool)SrvX_Debounce( (bool)(Com_stCrshIntsty >= Airbg_stCrshIntstyCrCtl_C)
                                          , &stAirbgCrCtlDisbl
                                          , &Airbg_CrCtlDisblDeb
                                          , DT
                                          );
   
        /* Update the cruise control disable status */
        SrvB_PutBit(*stAirbgCrCtl,AIRBG_CRCTL_DISBL,stCrCtlDisbl);
    }
    else
    {
        /* The debounce timer is reset but the debounced state is frozen*/
        SrvX_DebounceInit(&stAirbgCrshDet, stAirbgCrshDet.XOld, stAirbgCrshDet.XOld );
        SrvX_DebounceInit(&stAirbgCrCtlDisbl, stAirbgCrCtlDisbl.XOld, stAirbgCrCtlDisbl.XOld );

        /* If the FId, FId_AirbgFrmErr is inhibited, return Crash-Suspect as FALSE */
        stCrshSus = FALSE;
    }

    /* Update the crash suspect measuring point */
    Airbg_stCrshSus_mp = stCrshSus;

    /* Return the crash-detected information */
    return (stAirbgCrshDet.XOld);
}
__PRAGMA_USE__CODE__vehdev__NormalSpeed__END
#endif

