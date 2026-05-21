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
* $Namespace_:\Comp\CanTp$
* $Class_____:C$
* $Name______:CanTp_Shutdown$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "CanTp_Priv.h"

/**
 **************************************************************************************************
 * CanTp_Shutdown - API provided to COM Manager to Shutdown CanTp Module
 *
 * \param           void
 *
 * \retval          void
 * \seealso
 * \usedresources
 **************************************************************************************************
 */
#define CANTP_START_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

FUNC( void, CANTP_CODE ) CanTp_Shutdown( void )
{
    /* Set Main State variable of CanTp to CANTP_OFF, if it is CANTP_ON, else raise a DET error */
    if ( CanTp_MainState != CANTP_OFF )
	{
    	CanTp_MainState = CANTP_OFF;
	}
	else
	{
		/* CanTp_Shutdown is called before CanTp_Init */
		CANTP_DET_ERROR( CANTP_SHUTDOWN, CANTP_E_UNINIT )
	}
}

#define CANTP_STOP_SEC_ROM_CODE
#include "CanTp_Cfg_MemMap.h"

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     12.11.2013 PMJ3KOR
*   CSCRM00560860
* 
* AR40.7.0.0; 0     31.07.2013 NAL2KOR
*   CSCRM00545006_COMASSO_Changes
* 
* AR40.4.0.0; 0     04.07.2012 VEU2COB
*   Release AR40.4.0.0
* 
* AR40.4_2012-06; 1     03.07.2012 VEU2COB
*   BASD History Update
* 
* AR40.4_2012-06; 0     08.06.2012 VEU2COB
*   First Version with BASD Header for History
* 
* AR40.1.0.0; 1     28.09.2011 AMN2KOR
*   Updated file name for CamelCase naming convention
* 
* AR40.1.0.0; 0     26.08.2011 AMN2KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
