
/*
 ********************************************************************************************************************** 
 *
 * COPYRIGHT RESERVED, 2014 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ********************************************************************************************************************** 
 */
/*<VersionHead>
 * This File is generated using BCT Tool (automatically filled in) as listed below.
 *
 * $Generator__: rba_ComScl / AR40.16.0.0 	Module Package Version
 * $Editor_____: Editor version can not be generated! 		Tool Version
 * $Model______: 1.0.0.0 					ECU Parameter Definition Version
 *
 </VersionHead>*/
/* MANDATORY_INTERFACES:      */
#include "rba_Nds_CommonSettings.h"
#include "ComScl_Appl_Macros.h"
#include "ComScl_Appl_Flags.h"

/* MANDATORY_INTERFACES_END:  */

/* USED_INTERFACES:     */
#include "Com.h"

/* USED_INTERFACES_END: */

/* REALIZED_INTERFACES:     */
/* REALIZED_INTERFACES_END: */

/* SUPPORTED_SWITCH_SETTINGS:     */
/* SUPPORTED_SWITCH_SETTINGS_END: */

/******************************************************************************/
/* Deadline callback: ACC_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_ACC_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_ACC_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_ACC_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_ACC_01;
}
/******************************************************************************/
/* Deadline callback: Airbag_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Airbag_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Airbag_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Airbag_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Airbag_01;
}
/******************************************************************************/
/* Deadline callback: Airbag_02 */
/******************************************************************************/
void Com_RxTimeoutCbk_Airbag_02(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Airbag_02) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Airbag_02;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Airbag_02;
}
/******************************************************************************/
/* Deadline callback: Anhaenger_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Anhaenger_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Anhaenger_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Anhaenger_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Anhaenger_01;
}
/******************************************************************************/
/* Deadline callback: BEM_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_BEM_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_BEM_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_BEM_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_BEM_01;
}
/******************************************************************************/
/* Deadline callback: Charisma_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Charisma_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Charisma_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Charisma_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Charisma_01;
}
/******************************************************************************/
/* Deadline callback: Diagnose_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Diagnose_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Diagnose_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Diagnose_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Diagnose_01;
}
/******************************************************************************/
/* Deadline callback: EPB_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_EPB_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_EPB_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_EPB_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_EPB_01;
}
/******************************************************************************/
/* Deadline callback: ESP_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_ESP_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_ESP_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_ESP_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_ESP_01;
}
/******************************************************************************/
/* Deadline callback: ESP_02 */
/******************************************************************************/
void Com_RxTimeoutCbk_ESP_02(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_ESP_02) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_ESP_02;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_ESP_02;
}
/******************************************************************************/
/* Deadline callback: ESP_03 */
/******************************************************************************/
void Com_RxTimeoutCbk_ESP_03(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_ESP_03) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_ESP_03;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_ESP_03;
}
/******************************************************************************/
/* Deadline callback: ESP_05 */
/******************************************************************************/
void Com_RxTimeoutCbk_ESP_05(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_ESP_05) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_ESP_05;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_ESP_05;
}
/******************************************************************************/
/* Deadline callback: Einheiten_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Einheiten_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Einheiten_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Einheiten_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Einheiten_01;
}
/******************************************************************************/
/* Deadline callback: Gateway_05 */
/******************************************************************************/
void Com_RxTimeoutCbk_Gateway_05(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Gateway_05) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Gateway_05;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Gateway_05;
}
/******************************************************************************/
/* Deadline callback: Gateway_11 */
/******************************************************************************/
void Com_RxTimeoutCbk_Gateway_11(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Gateway_11) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Gateway_11;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Gateway_11;
}
/******************************************************************************/
/* Deadline callback: Getriebe_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Getriebe_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Getriebe_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_01;
}
/******************************************************************************/
/* Deadline callback: Getriebe_02 */
/******************************************************************************/
void Com_RxTimeoutCbk_Getriebe_02(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_02) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Getriebe_02;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_02;
}
/******************************************************************************/
/* Deadline callback: Getriebe_03 */
/******************************************************************************/
void Com_RxTimeoutCbk_Getriebe_03(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_03) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Getriebe_03;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_03;
}
/******************************************************************************/
/* Deadline callback: Getriebe_04 */
/******************************************************************************/
void Com_RxTimeoutCbk_Getriebe_04(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Getriebe_04) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Getriebe_04;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Getriebe_04;
}
/******************************************************************************/
/* Deadline callback: Kessy_02 */
/******************************************************************************/
void Com_RxTimeoutCbk_Kessy_02(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Kessy_02) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Kessy_02;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Kessy_02;
}
/******************************************************************************/
/* Deadline callback: Klemmen_Status_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Klemmen_Status_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Klemmen_Status_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Klemmen_Status_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Klemmen_Status_01;
}
/******************************************************************************/
/* Deadline callback: Klima_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Klima_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Klima_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Klima_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Klima_01;
}
/******************************************************************************/
/* Deadline callback: Kombi_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Kombi_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Kombi_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Kombi_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Kombi_01;
}
/******************************************************************************/
/* Deadline callback: Kombi_02 */
/******************************************************************************/
void Com_RxTimeoutCbk_Kombi_02(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Kombi_02) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Kombi_02;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Kombi_02;
}
/******************************************************************************/
/* Deadline callback: LS_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_LS_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_LS_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_LS_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_LS_01;
}
/******************************************************************************/
/* Deadline callback: LWI_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_LWI_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_LWI_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_LWI_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_LWI_01;
}
/******************************************************************************/
/* Deadline callback: Licht_hinten_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_Licht_hinten_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_Licht_hinten_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_Licht_hinten_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_Licht_hinten_01;
}
/******************************************************************************/
/* Deadline callback: OBD_Tankgeber_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_OBD_Tankgeber_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_OBD_Tankgeber_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_OBD_Tankgeber_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_OBD_Tankgeber_01;
}
/******************************************************************************/
/* Deadline callback: SCU_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_SCU_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_SCU_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_SCU_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_SCU_01;
}
/******************************************************************************/
/* Deadline callback: STH_01 */
/******************************************************************************/
void Com_RxTimeoutCbk_STH_01(void) {

	/* if there is DLC error, then timeout should not be set */
	if (!ComScl_IsRxPduDlcErrorNoTimeOut_STH_01) {

		/* Set timeout flag */
		ComScl_SetRxPduTimeoutError_STH_01;
	}

	ComScl_ResRxPduDlcErrorNoTimeout_STH_01;
}

