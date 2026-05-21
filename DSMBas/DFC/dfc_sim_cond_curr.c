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


/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - Legacy interface: Get actual values of similar conditions
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfc_inf.h"

/* check for system constants (and unsupported system conditions) */
#ifndef DFES_ACTVENHMTSIMCONDPID9F_SC
  #error >>>> 'DFES_ACTVENHMTSIMCONDPID9F_SC' undefined!
#endif

/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Returns engine speed current value for similar conditions
 *
 * Returns current PID 0C value (engine speed in freeze frame quantization)
 *
 * \return      uint16 - PID 0C current value (Engine Speed)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_GetCurrEngineSpeedP0C(void)
{
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;
    uint16  ret_val;    /* return value */

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    ret_val = mySimrCdnEnvData.engineSpeedP0C;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns current load value
 *
 * Returns current PID 04 value (load value in freeze frame quantization)
 *
 * \return      uint8 - PID 04 current value (load value)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrLoadCondP04(void)
{
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;
    uint8   ret_val;    /* return value */

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    ret_val = mySimrCdnEnvData.loadCondP04;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
/**
 ***************************************************************************************************
 * Updates a buffer with Fuel System Percentage Use
 *
 * Updates current PID 9F value (Fuel System Percentage Use in freeze frame quantisation) in a buffer
 *
 * \return      void
 * \param       *valBuf = pointer to a buffer to store current PID 9F value
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_GetFuelSysPerUsgP9F(uint8  *valBuf)
{
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;
    uint idx;            /* index for copying PID9F values */

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    for(idx = 0; idx < DFES_PID9F_ARR_SIZE; idx++)
    {
        valBuf[idx] = mySimrCdnEnvData.fuelSysP9F[idx];
    }

}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

/**
 ***************************************************************************************************
 * Returns current coolant temperature value
 *
 * Returns PID 05 current value (coolant temperature in freeze frame quantization)
 *
 * \return      uint8 - PID 05 current value (coolant temperature)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetCurrCoolTempP05(void)
{
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;
    uint8   ret_val;    /* return value */

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    ret_val = mySimrCdnEnvData.coolTempP05;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns engine speed threshold for similar conditions
 *
 * Returns PID 0C threshold (engine speed in freeze frame quantization)
 *
 * \return      uint16 - PID 0C threshold (Engine Speed)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint16 DSM_GetThresEngineSpeedP0C(void)
{
    return (DFES_GetThresSimCondN);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Returns load threshold
 *
 * Returns PID 04 threshold (load value in freeze frame quantization)
 *
 * \return      uint8 - PID 04 threshold (load value)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetThresLoadCondP04(void)
{
    return (DFES_GetThresSimCondR);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if DFES_ACTVENHMTSIMCONDPID9F_SC == 1
/**
 ***************************************************************************************************
 * Updates a buffer with Fuel System Percentage Use threshold values
 *
 * Updates PID 9F threshold values (Fuel System Percentage Use in freeze frame quantisation)
 *
 * \return      void
 * \param       *fThres = pointer to a buffer to store PID 9F threshold values
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_GetThresFuelSysUsgP9F(uint8 *fThres)
{
   uint idx;                          /* loop index */

   /* initialize all the elements of the array */
   for(idx = 0; idx < DFES_PID9F_ARR_SIZE ; idx++)
   {
        fThres[idx] = 0;
   }

   /* fThres for DFES_POS_PID9Fh_0 is not calculated since DFES_POS_PID9Fh_0 is not implemented*/

    fThres[DFES_POS_PID9Fh_1] = DFES_GetThresSimCondF1;
    fThres[DFES_POS_PID9Fh_2] = DFES_GetThresSimCondF2;
    fThres[DFES_POS_PID9Fh_3] = DFES_GetThresSimCondF3;
    fThres[DFES_POS_PID9Fh_4] = DFES_GetThresSimCondF4;
    fThres[DFES_POS_PID9Fh_5] = DFES_GetThresSimCondF5;
    fThres[DFES_POS_PID9Fh_6] = DFES_GetThresSimCondF6;
    fThres[DFES_POS_PID9Fh_7] = DFES_GetThresSimCondF7;
    fThres[DFES_POS_PID9Fh_8] = DFES_GetThresSimCondF8;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif

/**
 ***************************************************************************************************
 * Returns coolant temperature threshold
 *
 * Returns PID 05 threshold (coolant temperature in freeze frame quantization)
 *
 * \return      uint8 - PID 05 threshold (coolant temperature)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetThresCoolTempP05(void)
{
    return (DFES_GetThresSimCondT);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#if DFES_ACTVSIMRCDNPID03_SC == 1     
/**
 ***************************************************************************************************
 * Returns fuel system status for similar conditions
 *
 * Returns current PID 03 Byte A value (fuel system status in freeze frame quantization)
 *
 * \return      uint8 - PID 03 Byte A current value (Lambda control status)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START

uint8 DSM_GetCurrFuelSystemStatusP03A(void)
{

    uint8  ret_val;    /* return value */
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    ret_val = mySimrCdnEnvData.lamdaControlP03A;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

#if DFES_ACTVSIMRCDNPID03_SC == 1     
/**
 ***************************************************************************************************
 * Returns fuel system status for similar conditions
 *
 * Returns current PID 03 Byte B value (fuel system status in freeze frame quantization)
 *
 * \return      uint8 - PID 03 Byte B current value (Lambda control status)
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START

uint8 DSM_GetCurrFuelSystemStatusP03B(void)
{

    uint8  ret_val;    /* return value */
    DFES_dataEnvSimrCdnType mySimrCdnEnvData;

    /* read the latest sampled environment data set */
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_START();
    mySimrCdnEnvData = DFES_dataEnvSimrCdn;
    DSM_LCK_DATAENVSIMRCDNTYPE_ATOMIC_END();

    ret_val = mySimrCdnEnvData.lamdaControlP03B;

    return (ret_val);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif


#if DFES_ACTVSIMRCDNPID03_SC == 1 
/**
 ***************************************************************************************************
 * Returns the threshold cetral calibration for PID03 Byte A
 *
 *
 *
 * \return      uint8 - PID 03 Byte A threshold cetral calibration
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetMaskFuelSystemStatusP03A(void)
{
    return (DFES_Pid03ASimrCdnMsk_C);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif

#if DFES_ACTVSIMRCDNPID03_SC == 1 
/**
 ***************************************************************************************************
 * Returns the threshold cetral calibration for PID03 Byte B
 *
 *
 *
 * \return      uint8 - PID 03 Byte B threshold cetral calibration
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint8 DSM_GetMaskFuelSystemStatusP03B(void)
{
    return (DFES_Pid03BSimrCdnMsk_C);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif



