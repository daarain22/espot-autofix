/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 * @file rba_T15_Prv_Diagnosis.h
 * @brief Header for privat T15 functions for diagnosis
 */

#ifndef RBA_T15_PRV_DIAG_H_
#define RBA_T15_PRV_DIAG_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

#include "Std_Types.h"
#include "rba_T15_Cfg.h"
#include "Dem.h"


/*
 ***********************************************************************************************************************
 * Declarations
 ***********************************************************************************************************************
 */


/*
 * @brief Indicating active debounce direction
 */
typedef enum
{
    rba_T15_Deb_PreFault_e = 0,
    rba_T15_Deb_PreOk_e

}rba_T15_Deb_Direction_ten;

/*
 * @brief Structure for debounce service
 */
typedef struct
{
    uint32  val_u32;                            //!< Timer 3 Ticks [Cpu ticks]
    uint32  debPreFault_u32;                     //!< Debounce time ok => error [Cpu ticks]
    uint32  debPreOk_u32;                     //!< Debounce time or error => ok [Cpu ticks]
    rba_T15_Deb_Direction_ten debDirection_e; //!< Active debounce direction

}rba_T15_Deb_tst;

/* Structure which contains main diagnosis informations  */
typedef struct
{
    rba_T15_Diag_State_ten sM_en;     //!< State of T15 Diagnosis [Off, Ok, PreFault, ... ]
    rba_T15_Deb_tst   deb_st;                   //!< Debouncing/delay of states
    Dem_EventIdType demEventName;               //!< DemEventName which shall be reported
    boolean enableCondition_b;                  //!< Enable condition for switching the diagnosis off
    boolean faultCondition_b;                   //!< Fault condition (If FAULT => Go to state Fault. If OK go to state OK)
    boolean okCondition_b;                      //!< Fault condition (If FAULT => Go to state Fault. If OK go to state OK)
} rba_T15_Diag_Struct_tst;


/* Defines for enableCondtion*/
#define DISABLED 0
#define ENABLED 1


/*
 ***********************************************************************************************************************
 * External declarations => Defined in rba_T15_Integration_Cfg.c
 ***********************************************************************************************************************
 */

#define RBA_T15_START_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"
/* Callout for getting external terminal 15 signals received via Com layer*/
#if (defined(RBA_T15_CFG_DIAG))
    extern FUNC(void, RBA_T15_CODE) rba_T15_Diag_Callout_GetSigs(rba_T15_Signal_Pair_tst *pair_pst);
#endif

/* Enable Callout */
#if  (defined(RBA_T15_CFG_DIAG_COMINVLD))
    extern FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComInVld(void);
#endif

/* Enable Callout */
#if  (defined(RBA_T15_CFG_DIAG_COMOFF_HWON))
    extern FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComOff_HwOn(void);
#endif

/* Enable Callout */
#if  (defined(RBA_T15_CFG_DIAG_COMON_HWOFF))
    extern FUNC(boolean, RBA_T15_CODE) rba_T15_Diag_Callout_GetEnable_ComOn_HwOff(void);
#endif

#define RBA_T15_STOP_SEC_CODE
#include "rba_T15_Cfg_MemMap.h"


#define RBA_T15_START_SEC_CALIB_32
#include "rba_T15_Cfg_MemMap.h"



#define RBA_T15_STOP_SEC_CALIB_32
#include "rba_T15_Cfg_MemMap.h"

/* RBA_T15_PRV_DIAG_H_ */
#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

