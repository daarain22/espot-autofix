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

#ifndef _COVEH_H
#define _COVEH_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      {!Description MUST start in this line - replace text inclusive brackets!}
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * STC Section: include public header of the structural component Y
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * FCT Section: include all atomic components inside the structural component
 ***************************************************************************************************
 */

#if ((SWSVW_SYSOPM_SY == 0) && (COVMD_INHOUSE_SC == 0))
#include "coveh_calctrqprplimerr_pub.h"
#include "coveh_trqdescoord_pub.h"
#include "coveh_trqleadcoord_pub.h"
#endif


/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components which shall be exported
 ***************************************************************************************************
 */
#if (ECU_GENR_SY < 6)
	/* prototypes for AVS interface of CoVeh_ProdModeReq */
	uint8 CoVeh_ProdModeSetValue (uint8* stAdjVal);
	uint8 CoVeh_ProdModeGetValue (uint8* stAdjVal);

	/* prototypes for AVS interface of CoVeh_AdapTransptModeReq */
	uint8 CoVeh_AdapTransptModeSetValue (uint8* stAdjVal);
	uint8 CoVeh_AdapTransptModeGetValue (uint8* stAdjVal);

	/* prototypes for AVS interface of CoVeh_RstProdModeReq */
	uint8 CoVeh_RstProdModeSetValue (uint8* stAdjVal);
	uint8 CoVeh_RstProdModeGetValue (uint8* stAdjVal);

	#if (HEVTYP_SY > 0)
	/* prototypes for AVS interface of CoVeh_AftsModeReq */
		uint8 CoVeh_AftsModeSetValue (uint8* stAdjVal);
		uint8 CoVeh_AftsModeGetValue (uint8* stAdjVal);
	#endif

	/* prototypes for AVS interface of CoVeh_RollrModeReq */
	uint8 CoVeh_RollrModeGetValue(uint8* stAdjVal);
	uint8 CoVeh_RollrModeSetValue(uint8* stAdjVal);

	#if (HVDEACTVNMOD_SC > 0)
	/* prototypes for AVS interface of CoVeh_HVDeactvnMode */
		uint8 CoVeh_HVDeactvnModeStoreValue (uint8* stAdjVal);
		uint8 CoVeh_HVDeactvnModeGetValue (uint8* stAdjVal);
		uint8 CoVeh_HVDeactvnModeSetValue (uint8* stAdjVal);
	#endif

	#if (EOMACTVNENA_SC > 0)
	/* prototypes for AVS interface of CoVeh_EngOperModeReq */
		uint8 CoVeh_EngOperModeSetValue (uint8* stAdjVal);
		uint8 CoVeh_EngOperModeGetValue (uint8* stAdjVal);
	#endif
#endif
#endif /* _COVEH_H */
