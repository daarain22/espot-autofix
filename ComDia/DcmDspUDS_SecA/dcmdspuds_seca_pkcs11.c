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



#include "dcmdspuds_SecA_pkcs11.h"
#include "rba_memlay.h"
#include "rba_EcuSecu.h"
#include "rba_BswSrv.h"


#define RBA_MEMLAY_PKCS11_INIT_INDEX 0
#define RBA_MEMLAY_SECUACC_GENERATERANDOM_INDEX 1
#define RBA_MEMLAY_SECUACC_VERIFY_INDEX 2

static functionPointer_t functionPointers[] =
{
  { RBA_MEMLAY_PKCS11_INIT,
    NULL_PTR },
  { RBA_MEMLAY_SECUACC_GENERATERANDOM,
    NULL_PTR },
  { RBA_MEMLAY_SECUACC_VERIFY,
    NULL_PTR }

};
/*
 * Process: DcmDspUDS_SecA_HSM_Ini()
 *
 * Init function must be called in Ini, before any HSM-API call perform
 *
 *
 * */
void DcmDspUDS_SecA_HSM_Ini(void)
{
  uint32 i;
  rba_MemLay_InfoTable_tst *Ptr;

  for (i = 0; i < (sizeof(functionPointers) / sizeof(functionPointer_t)); i++)
  {
    uint32 ret_state = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID, functionPointers[i].ContentIdentifier, &Ptr);
    if (ret_state == E_OK)
    {
      void* retGetInfo_pv = rba_MemLay_GetAddresPtrFromInfotableEntry(Ptr);
      functionPointers[i].fPtr = retGetInfo_pv;
    }
    else
    {
        DCMDSPUDS_SECA_DET_ERROR(DCMDSPUDS_SECA_HSM_INTERFACE, DCM_HSM_NOT_FOUND);
    }
  }


  //  Init the HSM
  (void)DcmDspUDS_SecA_PKCS11_Initialize(NULL_PTR);

}



RBA_ECUSECU_CK_RV DcmDspUDS_SecA_PKCS11_Initialize(RBA_ECUSECU_CK_VOID_PTR pInitArgs_pv)
{
  RBA_ECUSECU_CK_RV retVal;
  if (functionPointers[RBA_MEMLAY_PKCS11_INIT_INDEX].fPtr == NULL_PTR )
  {
    retVal = RBA_ECUSECU_CKR_GENERAL_ERROR;
  }
  else
  {
    retVal = ((rba_EcuSecu_PKCS11Initialize_tfct*) functionPointers[RBA_MEMLAY_PKCS11_INIT_INDEX].fPtr)(pInitArgs_pv);
  }
  return retVal;
}

uint32 DcmDspUDS_EcuSecu_SecuAccGenerateRandom(uint8 idPK_u8, uint8* xSeed_pu8, uint32 numSeedMaxLength_u32,
        uint32* numSeedLength_pu32)
{
    uint32 retVal;

    if (functionPointers[RBA_MEMLAY_SECUACC_GENERATERANDOM_INDEX].fPtr == NULL_PTR)
    {
        retVal = RBA_ECUSECU_SECUACC_NOT_OK_E;
    }
    else
    {
        retVal =((rba_EcuSecu_SecuAccGenerateRandom_tfct*) functionPointers[RBA_MEMLAY_SECUACC_GENERATERANDOM_INDEX].fPtr)(
                        idPK_u8, xSeed_pu8, numSeedMaxLength_u32, numSeedLength_pu32);
    }
    return retVal;
}



uint32 DcmDspUDS_EcuSecu_SecuAccVerify(uint8 idPK_u8, P2VAR(uint8,AUTOMATIC,DCM_INTERN_DATA) xxKey_pu8, uint32 numKeyLength_u32)
{
    uint32 retVal;

    if (functionPointers[RBA_MEMLAY_SECUACC_VERIFY_INDEX].fPtr == NULL_PTR)
    {
        retVal = RBA_ECUSECU_SECUACC_NOT_OK_E;
    }
    else
    {
        retVal =((rba_EcuSecu_SecuAccVerify_tfct*) functionPointers[RBA_MEMLAY_SECUACC_VERIFY_INDEX].fPtr)(idPK_u8, xxKey_pu8, numKeyLength_u32);
    }
    return retVal;
}
