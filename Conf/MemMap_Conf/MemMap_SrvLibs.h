/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

#ifndef MEMMAP_H
#define MEMMAP_H
/* Mem Vendor ID */
#define MEM_VENDOR_ID         ((uint16)17)

/* MEM SW Major Version */
#define MEM_SW_MAJOR_VERSION  (1U)
/* MEM SW Minor Version */
#define MEM_SW_MINOR_VERSION  (0)
/* MEM SW Patch Version */
#define MEM_SW_PATCH_VERSION  (0)

/* MEM AR Major Version */
#define MEM_AR_MAJOR_VERSION  (1U)
/* MEM AR Minor Version */
#define MEM_AR_MINOR_VERSION  (0)
/* MEM AR Patch Version */
#define MEM_AR_PATCH_VERSION  (13U)

#endif
/*
  Identifier clash , upto 40 characters allowed
  MISRA Rule 92 violation : #undef should not be used.
  MemMap works with undefine and redefine principle.
*/
/*lint -idlen(40) -esym(961,92) */

#if defined (START_WITH_IF)


/*****************************************************************************
**                                 CRC                                      **
******************************************************************************/

#elif defined (CRC_START_SEC_CODE)
   #undef      CRC_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (CRC_STOP_SEC_CODE)
   #undef      CRC_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (CRC_START_SEC_CODE_SLOW)
   #undef      CRC_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (CRC_STOP_SEC_CODE_SLOW)
   #undef      CRC_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (CRC_START_SEC_CODE_FAST)
   #undef      CRC_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (CRC_STOP_SEC_CODE_FAST)
   #undef      CRC_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE


/*****************************************************************************
**                                 E2E                                      **
******************************************************************************/

#elif defined (E2E_START_SEC_CODE)
   #undef      E2E_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (E2E_STOP_SEC_CODE)
   #undef      E2E_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (E2E_START_SEC_CODE_SLOW)
   #undef      E2E_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (E2E_STOP_SEC_CODE_SLOW)
   #undef      E2E_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (E2E_START_SEC_CODE_FAST)
   #undef      E2E_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (E2E_STOP_SEC_CODE_FAST)
   #undef      E2E_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE



/*****************************************************************************
**                                 MFX                                      **
******************************************************************************/

#elif defined (MFX_START_SEC_CODE)
   #undef      MFX_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFX_STOP_SEC_CODE)
   #undef      MFX_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (MFX_START_SEC_CODE_SLOW)
   #undef      MFX_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFX_STOP_SEC_CODE_SLOW)
   #undef      MFX_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (MFX_START_SEC_CODE_FAST)
   #undef      MFX_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFX_STOP_SEC_CODE_FAST)
   #undef      MFX_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE


/*****************************************************************************
**                                 MFL                                      **
******************************************************************************/

#elif defined (MFL_START_SEC_CODE)
   #undef      MFL_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFL_STOP_SEC_CODE)
   #undef      MFL_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (MFL_START_SEC_CODE_SLOW)
   #undef      MFL_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFL_STOP_SEC_CODE_SLOW)
   #undef      MFL_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (MFL_START_SEC_CODE_FAST)
   #undef      MFL_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (MFL_STOP_SEC_CODE_FAST)
   #undef      MFL_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE

/*****************************************************************************
**                                 IFX                                      **
******************************************************************************/

#elif defined (IFX_START_SEC_CODE)
   #undef      IFX_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFX_STOP_SEC_CODE)
   #undef      IFX_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (IFX_START_SEC_CODE_SLOW)
   #undef      IFX_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFX_STOP_SEC_CODE_SLOW)
   #undef      IFX_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (IFX_START_SEC_CODE_FAST)
   #undef      IFX_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFX_STOP_SEC_CODE_FAST)
   #undef      IFX_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE

/*****************************************************************************
**                                 IFL                                      **
******************************************************************************/

#elif defined (IFL_START_SEC_CODE)
   #undef      IFL_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFL_STOP_SEC_CODE)
   #undef      IFL_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (IFL_START_SEC_CODE_SLOW)
   #undef      IFL_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFL_STOP_SEC_CODE_SLOW)
   #undef      IFL_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (IFL_START_SEC_CODE_FAST)
   #undef      IFL_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (IFL_STOP_SEC_CODE_FAST)
   #undef      IFL_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE

/*****************************************************************************
**                                 BFX                                      **
******************************************************************************/

#elif defined (BFX_START_SEC_CODE)
   #undef      BFX_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (BFX_STOP_SEC_CODE)
   #undef      BFX_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (BFX_START_SEC_CODE_SLOW)
   #undef      BFX_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (BFX_STOP_SEC_CODE_SLOW)
   #undef      BFX_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (BFX_START_SEC_CODE_FAST)
   #undef      BFX_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (BFX_STOP_SEC_CODE_FAST)
   #undef      BFX_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE

/*****************************************************************************
**                                 EFX                                      **
******************************************************************************/

#elif defined (EFX_START_SEC_CODE)
   #undef      EFX_START_SEC_CODE
   #define   MEMMAP_START_SEC_CODE
#elif defined (EFX_STOP_SEC_CODE)
   #undef      EFX_STOP_SEC_CODE
   #define MEMMAP_STOP_SEC_CODE

#elif defined (EFX_START_SEC_CODE_SLOW)
   #undef      EFX_START_SEC_CODE_SLOW
   #define   MEMMAP_START_SEC_CODE
#elif defined (EFX_STOP_SEC_CODE_SLOW)
   #undef      EFX_STOP_SEC_CODE_SLOW
   #define MEMMAP_STOP_SEC_CODE

#elif defined (EFX_START_SEC_CODE_FAST)
   #undef      EFX_START_SEC_CODE_FAST
   #define   MEMMAP_START_SEC_CODE
#elif defined (EFX_STOP_SEC_CODE_FAST)
   #undef      EFX_STOP_SEC_CODE_FAST
   #define MEMMAP_STOP_SEC_CODE

/* -------------------------------------------------------------------------- */
/* End of module section mapping                                              */
/* -------------------------------------------------------------------------- */

#endif




/*** End of file **************************************************************/
