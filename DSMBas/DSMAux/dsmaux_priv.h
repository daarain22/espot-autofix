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
 *********************************************************************
 * \moduldescription
 *          private header file for DSMAUX
 * \scope   API
 *********************************************************************
 */


#ifndef _DSMAUX_PRIV_H                     /* protect multiple includes             */
#define _DSMAUX_PRIV_H

/* this Variables are defined in the configuration. To make the code fit for library this
   external defintions must be coded fix here to be independent from generated files.
   Each variables will exist in each configuration */
__PRAGMA_USE__dsm__1_5ms__constant__s16__START
extern const DSM_TRGType  DTRG_DrivingCycleTimeFLC;
extern const DSM_TRGType  DTRG_DrivingCycleTimeHLC;
extern const DSM_TRGType  DTRG_WarmUpCycleTime;
__PRAGMA_USE__dsm__1_5ms__constant__s16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern uint8  DSMAUX_stClearDemand;   /* buffer for last processed trigger status                 */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END



/* _DSMAUX_PRIV_H   */
#endif
