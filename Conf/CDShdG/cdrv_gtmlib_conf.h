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
#ifndef CDRV_GTMLIB_CONF_H
#define CDRV_GTMLIB_CONF_H           /* Module Identifier */

/* The data structure has changed for GTM IP 1.5.x --> can be configured here */
#define CDSHDG_GTM_VER_LESS_1_5_x     0
#define CDSHDG_GTM_VER_1_5_x          1
#if((MCU_RB_MACHINE_TYPE==MCU_RB_IFX_UC1_DEV3))
  #define CDSHDG_GTM_VAR   CDSHDG_GTM_VER_LESS_1_5_x
#else
  #define CDSHDG_GTM_VAR   CDSHDG_GTM_VER_1_5_x
#endif

/* Interface for Us2Ticks (depends on used BSW) */
#define CDRV_US2TICKS rba_Gtm_Tbu0Us2Ticks
#define CDRV_TICKS2US rba_Gtm_Tbu0Ticks2Us

#if(MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/* IFX - Pulse Notify */
#define CDSHDG_GTMLIB_IRQMODE 2
#elif(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
/* JDP - Level */
#define CDSHDG_GTMLIB_IRQMODE 0
#else
#error ">>>> IRQ_MODE for complex drivers should be configured"
#endif

/* The MCS modules can be initized by the cdshdg_gtmlib_init module or by BSW09 or greater.
 * The cdshg_gtmlib functinality has to be used for BSW<09 or for BSW>=09 with CDrv modules which
 * are not adapted to BSW09-featues.
 * For all MCS modules it can be configured if the gtmlib should initialize it:
 *            TRUE  -> initialize
 *            FALSE -> do not initialize (done by BSW)        */
#define CDRV_GTMLIB_INIT_MCS0 FALSE
#define CDRV_GTMLIB_INIT_MCS1 FALSE
#define CDRV_GTMLIB_INIT_MCS2 FALSE
#define CDRV_GTMLIB_INIT_MCS3 FALSE

#endif  /* CDRV_GTMLIB_CONF_H */

