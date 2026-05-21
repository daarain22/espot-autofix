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

#ifndef DCMDSPUDS_DID_MANUAL_H_
#define DCMDSPUDS_DID_MANUAL_H_

#include "DcmDspUds_DID.h"
#if (DCM_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)

#include "NvM.h"

#define RBA_CBCONF_VERSION_ID (0x100)
#define RBA_CBCONF_VERSION_ID_MAX_LENGTH (400/8) /* Needs to match to the Config (400 Bits)*/

#define DCMDSPUDS_DID_VIN_LEN 17
#define DCMDSPUDS_DID_RSCOTSN_LEN 10
#define DCMDSPUDS_DID_PD_LEN 8
#define DCMDSPUDS_DID_CALIBID_LEN 16


extern uint16 rba_OsShell_Cntr20msTask;
extern Std_ReturnType DcmDspUds_DID_IBChkRequest(void);
extern void DcmDspUds_DID_bg(void);
extern void DcmDspUds_DID_NvMFirstInit_bg(void);
extern void DcmDspUDS_DID_RememberNRC(VAR(Dcm_NegativeResponseCodeType,AUTOMATIC) ErrorCode);

extern const uint8 DcmDspUds_DID_VIN_ca[DCMDSPUDS_DID_VIN_LEN];
extern const uint8 DcmDspUds_DID_RSCOTSN_ca[DCMDSPUDS_DID_RSCOTSN_LEN];
extern const uint8 DcmDspUds_DID_PD_ca[DCMDSPUDS_DID_PD_LEN];
#define DCM_START_SEC_SAVED_ZONE_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern uint8 DcmDspUds_DID_VIN_a[DCMDSPUDS_DID_VIN_LEN];
extern uint8 DcmDspUds_DID_RSCOTSN_a[DCMDSPUDS_DID_RSCOTSN_LEN];
extern uint8 DcmDspUds_DID_PD_a[DCMDSPUDS_DID_PD_LEN];
extern uint8 DcmDspUds_DID_CALIBID_a[DCMDSPUDS_DID_CALIBID_LEN];
#define DCM_STOP_SEC_SAVED_ZONE_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

/**
 * Read the VIN 0xF190
 * E_NOT_OK: VIN is not available / VIN was not written
 * E_OK: VIN was written to the pointer to which "data" points.
 * Exactly 17 Bytes will be written.
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror immediatly in the same time slot
 * If the data are not availilabe return E_NOT_OK immediatly
 * Each of the 17 characters in each VIN shall be one of the letters in the set:
 * [ABCDEFGHJKLMNPRSTUVWXYZ] ($41 - $48, $4A - $4E, $50, $52 - $5A), or a numeral in the set: [0123456789] ($30 - $39).
 */
Std_ReturnType Dcm_GetVin(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data);

/**
 * Read the length of the EROTAN 0xF196
 * The length needs to be returned immediatly.
 * The length shall not exceed 17 Bytes  */

uint8 Dcm_GetEROTANLength(void);
/**
 * Read the EROTAN: 0xF196
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM-mirror or from a calibration label immediately within this function call.
 * E_NOT_OK: EROTAN is not available
 * E_OK: EROTAN was written to the pointer to which "data" points with exactly the length as returned by Dcm_GetEROTANLength.
 * Exactly as many bytes as returned by Dcm_GetEROTANLength will be written
 * EROTAN shall report up to 17 printable ASCII characters.
 * Padding is not performed for this interface since this is protocol specific.
 */
Std_ReturnType Dcm_GetEROTAN(P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data);

/**
 * Read the number of CALIBIDS available in DCM (UDS name: ADIDID 0xF182)
 */
uint8 Dcm_GetNumOfCALIBIDs(void);


/**
 * Read the length of the CALIBID denoted by the idNumber
 * The length needs to be returned immediatly.
 * The length shall not exceed 16 Bytes
 * The parameter idNumber shall be in the range of 0 to Dcm_GetNumOfCALIBIDs()-1
 */
uint16 Dcm_GetCALIBIDLength(uint8 idNumber);


/**
 * Read the CALIBID: (UDS name: ADIDID 0xF182)
 * DCM_E_PENDING shall never be send. The data need to be copyied from a RAM mirror or calibration label immediately within this function call.
 * Exactly as many bytes as returned by Dcm_GetCALIBIDLength(idNumber)will be written for the function call to Dcm_GetCALIBID(idNumber, *data) to the address data is pointing to
 * Dcm_GetCALIBID shall report up to 16 printable ASCII characters.
 * Padding is not performed for this interface since this is protocol specific.
 * E_NOT_OK: CALIBID is not available
 * E_OK: CALIBID was written to the pointer to which "data" points.
 */
Std_ReturnType Dcm_GetCALIBID(uint8 idNumber, P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA)data);


#endif



#endif /* DCMDSPUDS_DID_H_ */
