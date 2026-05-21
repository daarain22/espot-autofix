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

#ifndef _ESC_PUB_H
#define _ESC_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  public interface of ESC
 *
 * \scope API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "memlay.h"
#include "rba_BswSrv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
 
 /* Local preprocessor constant ESC_STBUFSYNCPNDINIT */
/* ESC_STBUFSYNCPNDINIT Typ=sint8 */
#ifndef ESC_STBUFSYNCPNDINIT
#define ESC_STBUFSYNCPNDINIT 0L
#elif (ESC_STBUFSYNCPNDINIT != 0L)
#error >>>> 'ESC_STBUFSYNCPNDINIT' multiple defined
#endif
/* Local preprocessor constant ESC_STBUFSYNCPNDQUE */
/* ESC_STBUFSYNCPNDQUE Typ=sint8 */
#ifndef ESC_STBUFSYNCPNDQUE
#define ESC_STBUFSYNCPNDQUE 1L
#elif (ESC_STBUFSYNCPNDQUE != 1L)
#error >>>> 'ESC_STBUFSYNCPNDQUE' multiple defined
#endif
/* Local preprocessor constant ESC_STBUFSYNCPNDEMPTY */
/* ESC_STBUFSYNCPNDEMPTY Typ=sint8 */
#ifndef ESC_STBUFSYNCPNDEMPTY
#define ESC_STBUFSYNCPNDEMPTY 2L
#elif (ESC_STBUFSYNCPNDEMPTY != 2L)
#error >>>> 'ESC_STBUFSYNCPNDEMPTY' multiple defined
#endif
/* Local preprocessor constant ESC_STSYNCPREEOK */
/* ESC_STSYNCPREEOK Typ=sint8 */
#ifndef ESC_STSYNCPREEOK
#define ESC_STSYNCPREEOK 3L
#elif (ESC_STSYNCPREEOK != 3L)
#error >>>> 'ESC_STSYNCPREEOK' multiple defined
#endif
/* Local preprocessor constant ESC_STSYNCPRENOK */
/* ESC_STSYNCPRENOK Typ=sint8 */
#ifndef ESC_STSYNCPRENOK
#define ESC_STSYNCPRENOK -1L
#elif (ESC_STSYNCPRENOK != -1L)
#error >>>> 'ESC_STSYNCPRENOK' multiple defined
#endif
/* Local preprocessor constant ESC_STSYNCPRENOTSUSPENDED */
/* ESC_STSYNCPRENOTSUSPENDED Typ=sint8 */
#ifndef ESC_STSYNCPRENOTSUSPENDED
#define ESC_STSYNCPRENOTSUSPENDED -2L
#elif (ESC_STSYNCPRENOTSUSPENDED != -2L)
#error >>>> 'ESC_STSYNCPRENOTSUSPENDED' multiple defined
#endif
/* Local preprocessor constant ESC_STSYNCPRESTATENOK */
/* ESC_STSYNCPRESTATENOK Typ=sint8 */
#ifndef ESC_STSYNCPRESTATENOK
#define ESC_STSYNCPRESTATENOK -3L
#elif (ESC_STSYNCPRESTATENOK != -3L)
#error >>>> 'ESC_STSYNCPRESTATENOK' multiple defined
#endif
/* Local preprocessor constant ESC_STSYNCPREINVLDRNG */
/* ESC_STSYNCPREINVLDRNG Typ=sint8 */
#ifndef ESC_STSYNCPREINVLDRNG
#define ESC_STSYNCPREINVLDRNG -128L
#elif (ESC_STSYNCPREINVLDRNG != -128L)
#error >>>> 'ESC_STSYNCPREINVLDRNG' multiple defined
#endif



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

 #ifdef RBA_MEMLAY_DATA_RAM_ALL
/* use CPU instanced memory instead of an array element for each core */
/* IFX supports lokal RAM adressing in hardware. For JDP it is emulated with small adressing */
#  if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#    if (__GNUC__ >= 4)

extern sint32 ESC_tiSampling 	__attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));
extern sint32 ESC_tiSampling_s __attribute__ ((asection(".zbss.ram_all.a4","f=awBz")));

#    else

	
extern sint32 ESC_tiSampling __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));
extern sint32 ESC_tiSampling_s __attribute__ ((asection(".zbss.ram_all.a4","f=awz")));

#    endif

#  else
	
extern sint32 ESC_tiSampling __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));
extern sint32 ESC_tiSampling_s __attribute__ ((asection(".sbss.ram_all.a4","f=awBs")));

#  endif
/* just to be able to read/modify the data by debugger */

#endif



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

extern void ESC_Proc(void);
extern void ESC_Stack_Proc_Ini(void);
extern void ESC_Proc_SyncIni(void);
extern void ESC_Proc_SyncFirst(void);
extern void ESC_Schedule_Proc(void);
extern void ESC_Tasklink_Proc_Ini(void);

extern void ESC_PopSampTime_Proc(void);
extern void ESC_PushSampTime_Proc_1ms(void);
extern void ESC_PushSampTime_Proc_2ms(void);
extern void ESC_PushSampTime_Proc_5ms(void);
extern void ESC_PushSampTime_Proc_10ms(void);
extern void ESC_PushSampTime_Proc_20ms(void);
extern void ESC_PushSampTime_Proc_50ms(void);
extern void ESC_PushSampTime_Proc_100ms(void);
extern void ESC_PushSampTime_Proc_200ms(void);
extern void ESC_PushSampTime_Proc_1000ms(void);

extern void ESC_PushSampTime_SEGTIME_Proc(void);
extern void ESC_PushSampTime_PARTSEGTIME_Proc(void);

extern sint8 ESC_ActivateSyncPre( void );
extern void ESC_SyncPreSwActv_Task_Isr(void);

extern void ESC_SuperVisionSyncS0_Proc(void);
extern void ESC_SuperVisionSyncS1_Proc(void);
extern void ESC_SuperVisionMI_Proc(void);

/*
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 */

#define    DT    				ESC_tiSampling


/* _ESC_PUB_H */
#endif
