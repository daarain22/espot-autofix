/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


/*<VersionHead>
 * This Configuration File is generated using versions (automatically filled in) as listed below.
 *
 * Generator__: ComM / AR40.18.0.1                Module Package Version
 * Editor_____: ECU.WorX_2015.1.1                Tool Version
 * Model______: 2.3.0.4             ECU Parameter Definition Version
 *
 </VersionHead>*/



/* ---------------------------------------------------------------------*/
/* Inlcude section                                                      */
/* ---------------------------------------------------------------------*/
#include "ComM_Priv.h"



#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/*
 *  Name : ComM_MainFunction_0
 *  Description : Main function for Bus Type COMM_BUS_TYPE_CAN channel ComMChannel_PT_CAN
 *
 */
FUNC(void,COMM_CODE) ComM_MainFunction_0(void)
{
    ComM_LChannelMainFunction( 0 ) ;
}

/*
 *  Name : ComM_MainFunction_1
 *  Description : Main function for Bus Type COMM_BUS_TYPE_CAN channel ComMChannel_APPL_CAN
 *
 */
FUNC(void,COMM_CODE) ComM_MainFunction_1(void)
{
    ComM_LChannelMainFunction( 1 ) ;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"


#if (COMM_PNC_GW_ENABLED == STD_ON)



#endif // #if (COMM_PNC_GW_ENABLED == STD_ON)

#if (COMM_PNC_ENABLED == STD_ON)



#endif // #if (COMM_PNC_ENABLED == STD_ON)

/*----------------------------------------------------------------------*/

/************************************************************************/
