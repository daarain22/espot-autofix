//<BASDKey>
//-----------------------------------------------------------------------------
// COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of its contents to
// others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
//-----------------------------------------------------------------------------
// Administrative Information (automatically filled in)
// $Domain____:BASD$
// $Namespace_:\Comp\PduR$
// $Class_____:H_TPL$
// $Name______:MemMap_PduR$
// $Variant___:AR40.4.0.0$
// $Revision__:0$
//-----------------------------------------------------------------------------
//</BASDKey>

// ----------------------------------------------------------------------------
//! \file
//! \brief MemMap_PduR.h similar to AUTOSAR 3.1 Rev0001
//!
//! Design specification: AUTOSAR_SWS_MemoryMapping.pdf Version 3.1 Rev0001
//! The file MemMap.h is divided in subheaders to ease handling of components.
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
//  REMARKS   : This file allows to map variables, constants and code
//              of modules to individual memory sections. The user can
//              adapt the memory mapping to his ECU specific needs.
//
//              Important note 1: if specific variables and constants are
//              mapped to banked/paged memory, the related compiler
//              abstraction symbols must fit to these locations!
//
//              Important note 2: The section names passed via #pragmas must
//              be defined in the linker control and section map files!
// ----------------------------------------------------------------------------

// ----------------------------------------------------------------------------
// Multiple inclusion of this file is possible, intended and required according
// to the AUTOSAR spec. Do never add an multiple inclusion protection!
// ----------------------------------------------------------------------------

//  Published Informations ARREF:MEMMAP_Chapter_11.1
// These macros will not be defined here because this file shall have no
// multiple inclusion protection. So the macros <MSN>_AR_MAJOR_VERSION,
//  <MSN>_AR_MINOR_VERSION ... will be multiple defined. This can result in
// a lot of compiler and/or static tool checker warnings. So the version will
// here only noted inside comments:
//      MEMMAP_PDUR_VENDOR_ID  6
//      MEMMAP_PDUR_AR_MAJOR_VERSION  3
//      MEMMAP_PDUR_AR_MINOR_VERSION  1
//      MEMMAP_PDUR_AR_PATCH_VERSION  1
//      MEMMAP_PDUR_SW_MAJOR_VERSION  1
//      MEMMAP_PDUR_SW_MINOR_VERSION  0
//      MEMMAP_PDUR_SW_PATCH_VERSION  0


// ----------------------------------------------------------------------------
// The main idea of this configuration file is that normally all sections of
// which the name ends same, e.g. "_SEC_CODE", are mapped to the same pragma
// commands. To ease configuration und maintenance theses sections are mapped
// to the section names starting with "MEMMAP". The assignement to the
// configuratable pragma commands will then be done in the central file
// "MemMap.h". So it is expected, that an adaption of this file is not
// necessary.
// In the case sections of two components shall be mapped to different pragma
// commands this file has to be adapted in a way, that the pragma commands
// has to be adapted directly here.
// ----------------------------------------------------------------------------

// ---- Section mapping for PduR (PDU Router) ---------------------------------

// The following line (#if 0) allows that all code sections starts with #elif
#if 0
#elif defined(PDUR_START_SEC_CODE)
    #undef    PDUR_START_SEC_CODE
    #define MEMMAP_START_SEC_CODE
    // Insert pragma here only in case of specific sections for this module
#elif defined(PDUR_STOP_SEC_CODE)
    #undef    PDUR_STOP_SEC_CODE
    #define MEMMAP_STOP_SEC_CODE
    // Insert pragma here only in case of specific sections for this module

#elif defined(PDUR_START_SEC_VAR_UNSPECIFIED)
    #undef    PDUR_START_SEC_VAR_UNSPECIFIED
    #define MEMMAP_START_SEC_VAR_UNSPECIFIED
    // Insert pragma here only in case of specific sections for this module
#elif defined(PDUR_STOP_SEC_VAR_UNSPECIFIED)
    #undef    PDUR_STOP_SEC_VAR_UNSPECIFIED
    #define MEMMAP_STOP_SEC_VAR_UNSPECIFIED
    // Insert pragma here only in case of specific sections for this module

#elif defined(PDUR_START_SEC_CONST_UNSPECIFIED)
    #undef    PDUR_START_SEC_CONST_UNSPECIFIED
    #define MEMMAP_START_SEC_CONST_UNSPECIFIED
    // Insert pragma here only in case of specific sections for this module
#elif defined(PDUR_STOP_SEC_CONST_UNSPECIFIED)
    #undef    PDUR_STOP_SEC_CONST_UNSPECIFIED
    #define MEMMAP_STOP_SEC_CONST_UNSPECIFIED
    // Insert pragma here only in case of specific sections for this module

#endif  /* End of section mapping for PduR */

// -------- END OF FILE -------------------------------------------------------
