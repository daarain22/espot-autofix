/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Com$
* $Class_____:C$
* $Name______:Com_BusLoadManagement$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Com.h"
#include "Com_Priv.h"

/**************************************************************************************************/
/* Global variables                                                                               */
/**************************************************************************************************/

#if (COM_COMMON_TX_PERIOD == STD_ON)
#define COM_START_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"
VAR(uint16,COM_VAR) Com_ReducedPeriod_u16;
#define COM_STOP_SEC_VAR_CLEARED_16
#include "Com_MemMap.h"

/***************************************************************************************************
 Function name    : Com_ReduceBusload
 Syntax           : void Com_ReduceBusload(uint16 CommonPeriod)
 Description      :
   The below function is used to change the Periodicity of all the Tx frames (periodic mode IPDUs and periodic part
   of mixed mode IPDUs)to a new value irrespective of their
   current cycle time. This can be used in the scenario where the Bus load has to be reduced while the tester is
   flashing other ECU.
   Input period is expected in resolution of Com_MainFunctionTx() raster time.(for ex: If Com_MainFunctionTx()
   is configured in 10ms raster then for 30 seconds  Cycletime = 3000)
   All message period is not changed to new period immediately.If there are message scheduled to be transmitted ,
   then they will be transmitted with old period once. After this the period will be changed to new period.
NOTE :
    Event triggered transmission is not affected by this functionality.
 Parameter        : CommonPeriod - New period (interms of multiples of Com_mainFunctionTx() raster time)
 Return value     : void
****************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_ReduceBusload(VAR(uint16, AUTOMATIC) CommonPeriod)
{
  /* Check if COM module is initialised */
  if(Com_Uninit_Flag != COM_UNINIT)
  {
      Com_ReducedPeriod_u16 = CommonPeriod;
  }

}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"

/***************************************************************************************************
 Function name    : Com_RestoreBusload
 Syntax           : void Com_ReduceBusload(void)
 Description      :
   The below function is used to change the period of all the Tx frames to a old period from common TX period, set by
   function Com_ReduceBusload().
   After the call of the Com_ReduceBusload(), the configured period is applied immediately (ie the timer is loaded and
   started but the IPDU is not transmitted immediately).The periodic part of the IPDU is transmitted at
   the end of the configured period, respecting MDT.
 Parameter        : CycleTime - New period (interms of multiples of Com_mainFunctionTx() raster time)
 Return value     : void
****************************************************************************************************/
#define COM_START_SEC_CODE
#include "Com_MemMap.h"
FUNC(void, COM_CODE) Com_RestoreBusload (void)
{
    Com_TxIpduConstPtrType TxIPduConstPtr;
    Com_TxIpduRamPtrType TxIpduRamPtr;
    VAR( uint32_least, AUTOMATIC )   BufIdx;


    /* Check if COM module is initialised & common TX period is active */
    if((Com_Uninit_Flag != COM_UNINIT) && (Com_ReducedPeriod_u16 != 0))
    {
        Com_ReducedPeriod_u16 = 0;
        /* Loop through all TX IPDUs */
        TxIPduConstPtr = Com_TxIpdu;
        TxIpduRamPtr = Com_TxIpduRam_s;
        for (BufIdx = 0; BufIdx < COM_NUM_TX_IPDU; BufIdx++)
        {
            /* Reload the configured period for PERIODIC and MIXED mode IPDUs.
               These IPDUs will be transmitted with configured period , after this function call */
            /* The CurrentTxModePtr points to the structure information of the current TxModeState */
            if((TxIpduRamPtr->CurrentTxModePtr->Mode == (uint8)COM_TXMODE_PERIODIC)
                || (TxIpduRamPtr->CurrentTxModePtr->Mode == (uint8)COM_TXMODE_MIXED))
            {
                TxIpduRamPtr ->Com_Tick_Tx = TxIpduRamPtr->CurrentTxModePtr->TimePeriodFact;
            }

            TxIPduConstPtr++;
            TxIpduRamPtr++;
        }/* END for loop */
    }
}
#define COM_STOP_SEC_CODE
#include "Com_MemMap.h"
#endif /* COM_COMMON_TX_PERIOD */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     10.07.2015 BSH4KOR
*   CSCRM00881937;CSCRM00893937;CSCRM00782247;CSCRM00881967;CSCRM00881994;CSCRM0
*   0882012;CSCRM00882024;CSCRM00895818;CSCRM00896438;CSCRM00902183;CSCRM0091021
*   9;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00848828;CSCRM00874858;CSCRM00857403
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00585613	[COM40]Generate correct symbolic names for ComSignal, 
*   ComSignalGroup and ComGroupSignal
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582024	[Com] oAW TypeSystem BugFix
*   CSCRM00584437	BugFix: [Com4.0] Fix problem with timing of Rx Timeout 
*   notification call
*   CSCRM00582034 [Com AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS moduls
*   CSCRM00514166	[Com40] Optimize critical sections - refactor Tx part handling
*   CSCRM00543882	[ComStd AR40] Access method for calibration values must be 
*   accordingly AR40 Specification
*   CSCRM00540378	[ComStd] use SwAddrMethoden from CUCEL  CALIB and 
*   INTERNAL_VAR_INIT
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
* 
* AR40.6.0.0; 0     07.11.2012 KHS4KOR
*   CSCRM00459467|Com|[ComStd]additional function Com_SwitchIpduTxMode
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00439152 : [COM4.0]Disable/enable  Rx/Tx Pdu processing via XCP
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404127	[COM3.1] Replace bitfields by macro functions for bit 
*   manipulations
*   CSCRM00404129	[COM4.0] P10 Update-bits (Sender Side)
*   CSCRM00404130	[COM4.0] P12 InterModule Checks
*   CSCRM00404133	[COM4.0] P4 Sign extension
*   CSCRM00404135	[COM4.0] P6 MDT
*   CSCRM00404136	[COM4.0] P7 Handling of I-PDU Groups
*   CSCRM00404137	[COM4.0] P8 Reception Deadline Monitoring
*   CSCRM00404138	[COM4.0] P9 Validations
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   
*   CSCRM00404136 : [COM4.0] P7 Handling of I-PDU Groups
* 
* AR40.3.0.0; 2     21.03.2012 KNA1COB
*   Req:CSCRM00396524:[ComStd]Add registration of output artifacts to BAMF 
*   files.
*   Req:CSCRM00388880:[COMSTD]Introduce CamecCase typing for OAWscripts.
*   Req:CSCRM00389300:[ComStd] The Communication components shall support the 
*   BAMF (Build action manifest file) concept of the CDG.
*   Req:CSCRM00367654:[COM4.0] P1 Misc - 1
*   Req:CSCRM00367656:[COM4.0] P2 Misc - 2
*   Req:CSCRM00381473:[COM4.0] Compilation Error with the module 
*   COM_BUSLOADMANAGEMENT.C
*   Req:CSCRM00390340:[COM4.0] Remove existing signal gateway feature
* 
* AR40.3.0.0; 1     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
