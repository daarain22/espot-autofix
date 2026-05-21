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
</RBHead>*/

#ifndef RBA_OSSHELL_SWTRACE_H
#define RBA_OSSHELL_SWTRACE_H

#include "rba_OsShell_Cfg.h"
#include "Mcu.h"

/*********************************************************************/
/**           Gliwa T1 Category_1 ISR instrumentation               **/
/** The following macros are used for the instrumentation of CAT1   **/
/** ISRs. This macros will only be used in generated code.          **/
/**                                                                 **/
/** Do NOT use manually!                                            **/
/*********************************************************************/
#if(RBA_OSSHELL_SWTRACE == RBA_OSSHELL_SWTRACE_CONFIGURED)
#include "rba_SwTrace.h"
#   if(RBA_SWTRACE == RBA_SWTRACE_GLIWA_T1)
#       define RBA_OSSHELL_SWTRACE_START_CAT1(isr)                  \
{                                                                   \
rba_BswSrv_SuspendCoreLocalInt();                                   \
T1_TraceEventNoSusp(T1_START, T1_##isr##_ID);                       \
rba_BswSrv_ResumeCoreLocalInt();                                    \
}
#       define RBA_OSSHELL_SWTRACE_STOP_CAT1(isr)                   \
{                                                                   \
rba_BswSrv_SuspendCoreLocalInt();                                   \
T1_TraceEventNoSusp(T1_STOP, T1_##isr##_ID);                        \
rba_BswSrv_ResumeCoreLocalInt();                                    \
}
#   else
#       define RBA_OSSHELL_SWTRACE_START_CAT1(x)
#       define RBA_OSSHELL_SWTRACE_STOP_CAT1(x)
#   endif
#else
#   define RBA_OSSHELL_SWTRACE_START_CAT1(x)
#   define RBA_OSSHELL_SWTRACE_STOP_CAT1(x)
#endif

#endif
/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
