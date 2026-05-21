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
#include "engecu_airsys_inf.h"
#include "engecu_airsys_priv.h"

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

/**
 ***************************************************************************************************
 * EngECU_AirSys_Proc_Ini
 *
 * Initialisation of all the EngECU messages which are sent from ENGACTR and ENG10 CAN-frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__LowSpeed__START

void EngECU_AirSys_Proc_Ini(void)
{
    /* Initialize the send messages */
    initValueRAM(PRES_HPA_ZERO  ,&Com_pDiffIntMnf);
    initValueRAM(0              ,&Com_stPDiffIntMnf);
    initValueRAM(0              ,&Com_stIntMnfLPDyn);

}

__PRAGMA_USE__CODE__comcil__LowSpeed__END

/**
 ***************************************************************************************************
 * EngECU_AirSys_Proc
 *
 * Process related to Engine ECU for the calculation of messages of ENGACTR and ENG10 CAN-frame.
 *
 * \param   void
 * \arg     None
 * \return  void
 * \retval  None
 * \seealso
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__comcil__NormalSpeed__START

void EngECU_AirSys_Proc(void)
{
    /* Calculate the intake manifold pressure */
    #if(CMBTYP_SY == CMBTYP_GS)

        EngECU_AirSys_DiffIntMnf_inl();

    #endif

    #if((CMBTYP_SY == CMBTYP_GS) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0))

        EngECU_AirSys_IntMnfLPDyn_inl();
    
    #endif
}

__PRAGMA_USE__CODE__comcil__NormalSpeed__END

/**
 ***************************************************************************************************
 * EngECU_AirSys_DiffIntMnf_inl
 *
 * This function calculates the difference between intake manifold pressure and environment pressure
 * and calculates if the manifold pressure is calculated or measured
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Relative Inner torque without External intervention information
 * \seealso SrvB_Sub16
 ***************************************************************************************************
 */
#if(CMBTYP_SY == CMBTYP_GS)

static inline void EngECU_AirSys_DiffIntMnf_inl(void)
{
    /* Calculate the difference between intake manifold pressure and environment pressure */
    Com_pDiffIntMnf = SrvB_Max((SrvB_Sub16(EnvP_p, Com_pIntMnf)), PRES_HPA_ZERO);

    /* manifold pressure is calculated or measured */
    if ( DSM_GetDscPermission(FId_ComEnvP) != FALSE )
    {
        (Com_stPDiffIntMnf = Com_stPIntMnf);
    }
    else
    {
        (Com_stPDiffIntMnf = FALSE);
    }

}
#endif

/**
 ***************************************************************************************************
 * EngECU_AirSys_IntMnfLPDyn_inl
 *
 * This function calculates the difference between intake manifold pressure and environment pressure
 * and calculates if the manifold pressure is calculated or measured
 *
 * \param   void
 * \arg     None
 * \return  sint16
 * \retval  Relative Inner torque without External intervention information
 * \seealso SrvB_Sub16
 ***************************************************************************************************
 */
#if((CMBTYP_SY == CMBTYP_GS) && ((COM_STCANVERMSK_SY & COM_STCANVERMSK_V4) > 0))

static inline void EngECU_AirSys_IntMnfLPDyn_inl(void)
{

static bool Com_stENG10TxTogOld;       /* variable for storing old value of Com_stENG10TxTog */
static uint16 Com_pDiffIntMnfMaxInt;   /* variable for storing max intake manifold pressure*/
static uint16 Com_pDiffIntMnfLstSnd;   /* variable for storing last sent intake manifold pressure*/

    /* Update the max value of intake manifold pressure since last transmit*/
    if (Com_pDiffIntMnf > Com_pDiffIntMnfMaxInt)
    {
        Com_pDiffIntMnfMaxInt = Com_pDiffIntMnf;
    }

    /* Setting Com_stIntMnfLPDyn according to the difference between the actual value, */
    /* last sent value and the max value */
    if ((Com_pDiffIntMnfMaxInt > (Com_pDiffIntMnfLstSnd + COM_DIFFINTMNFLPDYN)) &&
        (Com_pDiffIntMnfMaxInt > (Com_pDiffIntMnf + COM_DIFFINTMNFLPDYN)))
    {
        (Com_stIntMnfLPDyn = FALSE);
    }
    else
    {
        (Com_stIntMnfLPDyn = TRUE);
    }

    /*Reset max value, set last sent value when the message motor_10 was sent */
    if (SrvB_EdgeBipol(Com_stENG10TxTog, &Com_stENG10TxTogOld) != FALSE)
    {
        Com_pDiffIntMnfMaxInt = 0;
        Com_pDiffIntMnfLstSnd = Com_pDiffIntMnf;
    }
}
#endif
