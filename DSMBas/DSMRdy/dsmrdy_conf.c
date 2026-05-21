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
#include "dsmrdy_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/* pointer to calibration arrays which contain                     */
/* the assignment of DFC to the readiness groups                   */
const uint16 * DSMRdy_adAsgnDFC2Grp;

/* pointer to auxiliary clb parameters for Rdy                     */
const DSMRdy_CalParAccess * DSMRdy_adAuxCalPar;

#if DSM_CONF_SUP_DSMRDY_CT > 0
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
/* counters for visualisation 4 counters for each group, to count  */
/* Ready, Supported, Complete and Active                           */
uint8   DSMRdy_Ct[DSMRDY_NUM_ALL_GRP * 4u];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END
#endif

#if DSM_CONF_SUP_DSMRDY_XWHY > 0
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* reason measurement points 3 measurement points for each group   */
/* for reason for Ready, Active and Locked                         */
uint16  DSMRdy_Why[DSMRDY_NUM_ALL_GRP * 3u];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

    #if (DSMRDY_SUPPID41_SY > 0) && (DSMRDY_FIDINH_SUP > 0)
    __PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
    uint16  DSMRdy_WhyFIdInh[DSMRDY_NUM_ALL_GRP];
    __PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
    #endif

    #if (DSMRDY_SUPPID41_SY > 0) && (DSMRDY_ENVCOND_SUP > 0)
    __PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
    uint16  DSMRdy_WhyEnvCond[DSMRDY_NUM_ALL_GRP];
    __PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
    #endif

#endif


#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma section    */
/* statement for ENVRAM                                            */
__PRAGMA_USE__RENESAS_DSM_ENVRAM_START
#endif

/* ready (complete) status of all readiness groups NONVOLATILE     */
MEMLAY_USE_ENVRAM(uint16, DSMRdy_stGrpRdy);

#if (DSMRDY_SUPPID41_SY > 0)
/* complete status PID41 of all groups stored for next driving     */
/* cycle (afterrun) NONVOLATILE                                    */
/*MEMLAY_USE_ENVRAM (uint32, DSMRdy_xPId41);                       */
#endif

#ifdef RENESAS_SHC
/* Implementation for Renesas Compiler requires #pragma section    */
/* statement for ENVRAM                                            */
__PRAGMA_USE__RENESAS_DSM_ENVRAM_END
#endif

/* complete status PID1 of all groups stored for next driving      */
/* cycle (afterrun) NONVOLATILE should be changed to               */
/* MEMLAY_USE_ENVRAM (uint32, DSMRdy_xPId1);                       */
__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
uint32  DSMRdy_xPId1;
#if (DSMRDY_SUPPID41_SY > 0)
uint32  DSMRdy_xPId41;
#endif
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END



/**
 ***************************************************************************************************
 * Provide calibration parameter adress for use in library code.
 *
 * The calibration parameter can not be used within the library direct, because they are
 * configuration dependent. So only a pointer to the beginning is used instead. This pointer
 * can be updated from the library code by calling this function.
 *
 * \param            void
 * \return           void
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMRdy_UpdtCalPt(void)
{
    const void* calPtr_p;
    /* for DAMOS a structure is generated which must be casted into a uint16 pointer type */
    calPtr_p = &(DSMRdy_Grp);
    DSMRdy_adAsgnDFC2Grp = (const uint16 *) calPtr_p;
    calPtr_p = &(DSMRdy_X);
    DSMRdy_adAuxCalPar   = (const DSMRdy_CalParAccess *) calPtr_p;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Provide access to ENVRAM status messages for use in library code.
 *
 * Because the header can not be used within the library direct, this function is used
 *
 * \param            void
 * \return           ENVRAM status 0 = ENVRAM is valid, 1 = ENVRAM is invalid
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSMRdy_EnvRamInvld(void)
{
    return(Eep_EnvRamInvld);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
