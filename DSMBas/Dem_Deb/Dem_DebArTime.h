/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dem$
* $Class_____:H$
* $Name______:Dem_DebArTime$
* $Variant___:AR40.8.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


#ifndef DEM_DEBARTIME_H
#define DEM_DEBARTIME_H



#include "Dem_Types.h"


typedef struct
{
   sint16 TimeFailedThreshold;
   sint16 TimePassedThreshold;
   sint16 FDCThreshold;
} Dem_DebArTime_ParamSet;

#define DEM_START_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

uint8_least Dem_DebArTime_Filter (Dem_EventIdType EventId, Dem_EventStatusType* status, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve);
void        Dem_DebArTime_GetLimits (const void* paramSet, uint16 paramIndex, sint16_least* MinThreshold, sint16_least* MaxThreshold);
void        Dem_DebArTime_Cyclic (Dem_EventIdType EventId, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve);

#define DEM_STOP_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 2     17.07.2014 SAL2COB
*   CSCRM00501728
* 
* AR40.8.0.0; 1     21.03.2014 VSA2COB
*   CSCRM00619537
* 
* AR40.8.0.0; 0     11.03.2014 VSA2COB
*   CSCRM00619537_Comassochanges
* 
* AR40.7.0.0; 1     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 0     19.11.2013 BRM2COB
*   
* 
* AR40.5.0.0; 1     18.11.2013 BPE4COB
*   CSCRM00560880: [Dem] Provided Memmap header
* 
* AR40.5.0.0; 0     03.12.2012 KAN1COB
*   
* 
* AR40.4.0.0; 1     27.06.2012 BRM2COB
*   GIT to eASEE 27-06
* 
* AR40.4.0.0; 0     14.02.2012 CLH2SI
*   GIT-SYNC: a0008d733d3a94fa3e0a3e39260972344e821bef
* 
* AR40.0.0.1; 2     12.12.2011 ALA2ABT
*   Git Commit:b21a116571d3e20441afe258ab336b12b1970d77
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
