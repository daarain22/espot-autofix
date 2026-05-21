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

/* global types */
#include "common.h"

/* module interface */
#include "engecu_engflx_inf.h"
#include "engecu_engflx_priv.h"


/*
 ***************************************************************************************************
 * Variables                                    -
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_Proc_ini
 * Function description : Init process for the messages
 *
 * Input messages       : Name                     Description
 *                        none                     -
 *
 * Output messages      : Name                     Description
 *                        Com_nEngMaxTrq           Speed at maximum torque
 *                        Com_trqEngMax            Maximum torque information
 *                        Com_numVlv               Number of valves per cylinder
 *
 * Return value         : Name                     Description
 *                        void                     -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Engflx_Proc_ini(void)
{
    /* init send messages */
    Com_nEngMaxTrq   = Com_nENG5MuxInfo1_C;
    Com_trqEngMax    = Com_trqENG5MuxInfo0_C;
    Com_numVlv       = Com_numVlv_C;
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_Proc
 * Function description : Engine Flexia process implementation
 *
 * Input messages       : Name                    Description
 *                        none                        -
 *
 * Output messages      : Name                     Description
 *                        Com_nEngMaxTrq           Speed at maximum torque
 *                        Com_trqEngMax            Maximum torque information
 *                        Com_numVlv               Number of valves per cylinder
 *
 * Return value         : Name                     Description
 *                        void                        -
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_Engflx_Proc(void)
{
    /* check if ENGFLX frame is enabled */
    if ( EngECU_Engflx_IsFrmEna_inl() != FALSE )
    {
        /* Get information about Speed at maximum torque */
        Com_nEngMaxTrq = EngECU_Engflx_NMaxTrq_inl();

        /* Get Maximum torque information */
        Com_trqEngMax = EngECU_Engflx_TrqEngMax_inl();

        /* Get Info. about number of valves per cylinder */
        Com_numVlv = EngECU_Engflx_Vlv_inl();
    }
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_IsFrmEna_inl
 * Function description : Checks if ENGFLX frame is enabled.
 *
 * Input messages       : Name                    Description
 *                        Com_stFrmTxEna          bit mask of enabled TX messages
 *
 * Output messages      : Name                    Description
 *                        none                    -
 *
 * Return value         : Name                    Description
 *                        bool                    TRUE if ENGFLX frame is enabled, FALSE otherwise
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline bool EngECU_Engflx_IsFrmEna_inl(void)
{
    return ComCIL_GetFrmEna(Com_stFrmTxEna, (uint8)COM_TXFRM_ENGFLX_BP);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_NMaxTrq_inl
 * Function description : Speed at maximum torque information is updated in to the message
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_nENG5MuxInfo1_C     Speed at maximum torque
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_Engflx_NMaxTrq_inl(void)
{
   /* Speed at maximum torque */
    return (Com_nENG5MuxInfo1_C);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_TrqEngMax_inl
 * Function description : Maximum torque information is updated in to the message
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_trqENG5MuxInfo0_C   Maximum torque
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint16 EngECU_Engflx_TrqEngMax_inl(void)
{
   /* Maximum torque */
    return (Com_trqENG5MuxInfo0_C);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END

/*
 ***************************************************************************************************
 * Function Name        : EngECU_Engflx_Vlv_inl
 * Function description : Number of valves per cylinder
 *
 *
 * Input messages       : Name                    Description
 *                        None                    None
 *
 * Return value         : Name                    Description
 *                        Com_numVlv_C            Number of valves per cylinder
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

inline uint8 EngECU_Engflx_Vlv_inl(void)
{
   /* Number of valves per cylinder */
    return (Com_numVlv_C);
}
__PRAGMA_USE__CODE__comcil__LowSpeed__END


