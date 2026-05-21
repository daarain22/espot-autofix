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


/*
 ***************************************************************************************************
 *    Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "accpr_inf.h"
#include "accpr_priv.h"


/*
 ***************************************************************************************************
 *    Variables
 ***************************************************************************************************
 */

// Function pointer to GetEcuMode function of MemLay
static uint32 (* AccPr_EcuSecu_GetEcuMode_pfn)(rba_EcuSecu_EcuMode_StM_tst *param1_ps) = NULL;
// Structure used as parameter for GetEcuMode function of MemLay
static rba_EcuSecu_EcuMode_StM_tst AccPrEcuMode_st;


/*
 ***************************************************************************************************
 *    Functions
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * AccPr_ChkAccPermExt
 *
 * Implementation of the MDG1 AccPr interface function AccPr_ChkAccPermExt.
 * This function checks if a read or write access to a requested memory area
 * is currently allowed or not. The memory area is specified by its memory start
 * address and size.
 *
 * \param       arg_adStart_u32     a pointer to memory area, i.e. the start address
 * \param       arg_size_u32        the length of the memory area (in bytes)
 * \param       arg_direction_u8    type of access (read or write)
 * \param       arg_accPerm_u16     bit position of the permission level currently active in ECU
 *                                  Example: For default level do not simply pass "ACCPR_DEFAULT",
 *                                  instead use "(uint16)(1 << ACCPR_DEFAULT)" or "(uint16)ACCPR_BP_DEFAULT"
 *                                  
 * \retval      _stRetVal_u16
 *              ACCPR_PERMDENIED_DU16
 *              ACCPR_OK_DU16
 *              ACCPR_CNC_DU16
 *              ACCPR_INVALID_ADDRESS_DU16
 *
 ***************************************************************************************************
 */

uint16 AccPr_ChkAccPermExt(
        uint32 arg_adStart_u32,
        uint32 arg_size_u32,
        uint8  arg_direction_u8,
        uint16 arg_accPerm_u16 )
{
    uint16 _stRetVal_u16;   // return value
    uint16 _tempPerm_u16;   // temporary permission level
    uint32 _arg_adEnd_u32  = arg_adStart_u32 + (arg_size_u32 - 1); // derive end address of requested memory area
    boolean _isDevECU      = FALSE; // flag for dev/series ECU, default is series ECU (more restrictions)
    boolean _isStatSectHit = FALSE; // flag indicates that at least one static section affected
    boolean _isExitForLoop = FALSE; // flag indicates that for loop must be left immediately (introduced to remove QAC warning)
    uint16 _i;                      // helper variable
    // Variables for interaction with MemLay/EcuSecu
    uint32 _MemlayRetVal = 0;           // return value of called MemLay services
    void *_MemlayFuncAddrPtr = NULL;    // return function address pointer
    rba_MemLay_InfoTable_tst *_MemlayInfoTabEntryPtr = NULL; // pointer to MemLay info tab entry

    // Check for valid parameters and conditions that lead to CNC, possible reasons are:
    // - (a) parameter arg_direction_u8 is out of range
    // - (b) requested size is zero
    // - (c) start address of requested memory area is higher than its end address (32-bit overflow)
    // - (d) there are no static sections configured at all
    if (    ((arg_direction_u8 != ACCPR_ST_READ) && (arg_direction_u8 != ACCPR_ST_WRITE))   // (a)
        ||  (arg_size_u32 == 0)                 // (b)
        ||  (arg_adStart_u32 > _arg_adEnd_u32)  // (c)
        ||  (NUM_STAT_SECTIONS == 0) )          // (d)
    {
        _stRetVal_u16 = ACCPR_CNC_DU16;
    }
    // Check all conditions to immediately deny access, possible reasons are:
    // - (a) passed permission level is already 0x0000
    // - (b) requested memory area starts before first static section
    // - (c) requested memory area ends after last static section
    else if (   (arg_accPerm_u16 == 0x0000) // (a)
            ||  (arg_adStart_u32 < AccPr_StatTable[0].adStart_u32)  // (b)
            ||  (_arg_adEnd_u32  > AccPr_StatTable[(NUM_STAT_SECTIONS-1)].adEnd_u32) )   // (c)
    {
        _stRetVal_u16 = ACCPR_PERMDENIED_DU16;
    }
    else
    {
        // Set initial permission level and return value
        _tempPerm_u16 = arg_accPerm_u16;
        _stRetVal_u16 = ACCPR_PERMDENIED_DU16;  // default return value is: permission denied

        //--------------------------------------------
        //---- (1) Get ECU mode info from EcuSecu ----
        //--------------------------------------------

        _MemlayRetVal = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_ECUSECUSRV0_SUBID,
            RBA_MEMLAY_ECUSECU_GETECUMODE, &_MemlayInfoTabEntryPtr );
        if (_MemlayRetVal == E_OK)
        {
            // Get function pointer to GetEcuMode function of EcuSecu
            _MemlayFuncAddrPtr =  rba_MemLay_GetAddresPtrFromInfotableEntry(_MemlayInfoTabEntryPtr);
            /* MISRA RULE 11.1 VIOLATION: Cast between a pointer to function is needed (CDG-MemLay-Demand) */
            AccPr_EcuSecu_GetEcuMode_pfn = (uint32 (*)(rba_EcuSecu_EcuMode_StM_tst *param1_ps)) _MemlayFuncAddrPtr;

            // Call GetEcuMode function
            if (AccPr_EcuSecu_GetEcuMode_pfn != NULL)
            {
                if (AccPr_EcuSecu_GetEcuMode_pfn(&AccPrEcuMode_st) == RBA_ECUSECU_ECUMODE_APPLICATION_E)
                {
                    _isDevECU = TRUE;   // development ECU detected, Note: In all other
                    // cases (incl. error cases) _isDevECU is still FALSE by default.
                }
            }
        }

        //-----------------------------------------------------------
        //---- (2) Check of static table ----------------------------
        //-----------------------------------------------------------

        // Find all static sections that contain either partly or completely the requested memory area
        for (_i = 0; (_i < NUM_STAT_SECTIONS); _i++)
        {
            // Check if the requested memory area affects static section _i:
            // - NOT ( (a) requested memory area completely before section _i, OR
            // -       (b) requested memory area completely after section _i )
            if ( !(   (_arg_adEnd_u32  < AccPr_StatTable[_i].adStart_u32)   // (a)
                   || (arg_adStart_u32 > AccPr_StatTable[_i].adEnd_u32) ) ) // (b)
            {
                //-----------------------------------------
                //---- Static section _i is affected ------
                //-----------------------------------------

                _isStatSectHit = TRUE;  // set flag, that at least one static section affected
                _isExitForLoop = FALSE; // set flag, that for loop must not break (overcome QAC warning)

                // Gap detection: Check if requested memory area started before static section _i
                if (arg_adStart_u32 < AccPr_StatTable[_i].adStart_u32)
                {
                    if (_i == 0) // special handling for first static section
                    {
                        _tempPerm_u16 = 0x0000;
                        _isExitForLoop = TRUE;  // leave for loop, do not inspect remaining static sections
                    }
                    else    // handling for all but first static section
                    {
                        // Check if there is an address gap between static sections (_i-1) and _i
                        if ((AccPr_StatTable[_i-1].adEnd_u32+1) != AccPr_StatTable[_i].adStart_u32)
                        {
                            _tempPerm_u16 = 0x0000;
                            _isExitForLoop = TRUE;  // leave for loop, do not inspect remaining static sections
                        }
                    }
                }

                if (!_isExitForLoop)  // do not execute when for loop must be left (overcome QAC warning)
                {
                    // Check for type of requested access (read or write)
                    if (arg_direction_u8 == ACCPR_ST_READ)
                    {
                        // Read access is requested, now check if development or series ECU
                        if (_isDevECU)
                        {
                            _tempPerm_u16 &= AccPr_StatTable[_i].readProtMaskDev_u16;
                        }
                        else
                        {
                            _tempPerm_u16 &= AccPr_StatTable[_i].readProtMaskSer_u16;
                        }
                    }
                    else
                    {
                        // Write access is requested, now check if development or series ECU
                        if (_isDevECU)
                        {
                            _tempPerm_u16 &= AccPr_StatTable[_i].writeProtMaskDev_u16;
                        }
                        else
                        {
                            _tempPerm_u16 &= AccPr_StatTable[_i].writeProtMaskSer_u16;
                        }
                    }

                    // Check if external function must be called, details:
                    // - (a) there is an external function is configured
                    // - (b) make sure access decision is not already final (denied)
                    if (    (AccPr_StatTable[_i].extFunc_pf != NULL)    // (a)
                        &&  (_tempPerm_u16 != 0x0000) )                 // (b)
                    {
                        // Call external function that is configured for static section _i
                        _tempPerm_u16 &= (AccPr_StatTable[_i].extFunc_pf)(arg_adStart_u32, arg_size_u32, arg_direction_u8);
                    }

                    // Check if access decision is already final, i.e. denied
                    if (_tempPerm_u16 == 0x0000)
                    {
                        _isExitForLoop = TRUE;  // leave for loop, do not inspect remaining static sections
                    }
                    // Gap detection: Check if requested memory area continues after static section _i
                    else if (_arg_adEnd_u32 > AccPr_StatTable[_i].adEnd_u32)
                    {
                        if (_i == (NUM_STAT_SECTIONS-1))  // special handling for last static section
                        {
                            _tempPerm_u16 = 0x0000;
                            _isExitForLoop = TRUE;  // leave for loop, do not inspect remaining static sections
                        }
                        // Handling for all but last static section; one level up to overcome QAC warning
                        else if ((AccPr_StatTable[_i].adEnd_u32+1) != AccPr_StatTable[_i+1].adStart_u32)
                        {
                            // There is an address gap between static sections _i and (_i+1)
                            _tempPerm_u16 = 0x0000;
                            _isExitForLoop = TRUE;  // leave for loop, do not inspect remaining static sections
                        }
                        else
                        {
                            // There is no address gap between static sections _i and (_i+1)
                        }
                    }
                    else
                    {
                        // The requested memory area ends in static section _i.

                        // The remaining static sections can be skipped because the
                        // AccPr_StatTable[] has been sorted by the AccPr Perl script.
                        _isExitForLoop = TRUE;  // leave for loop, because remaining static sections have higher addresses
                    }
                }
                if (_isExitForLoop)
                {
                    break;  // leave for loop; one central break statement to overcome QAC warning
                }
            }
        }   // for loop over all static sections

        // Check if no static section was affected, possible reasons are:
        // - requested memory area is completely before whole range of static sections
        // - requested memory area is completely after whole range of static sections
        // - requested memory area is completely within a gap between two static sections
        if (!_isStatSectHit)
        {
            _tempPerm_u16 = 0x0000;
        }

#if (NUM_DYN_SECTIONS > 0)
        //-----------------------------------------------------------
        //---- (3) Check of dynamic table ---------------------------
        //-----------------------------------------------------------

        // Check if inspecting the dynamic table is necessary or not, i.e.
        // - (a) access decision is not already final (denied)
        // - (b) there is at least one dynamic section configured
        if (    (_tempPerm_u16 != 0x0000)   // (a)
            &&  (NUM_DYN_SECTIONS > 0) )    // (b)
        {
            for (_i = 0; (_i < NUM_DYN_SECTIONS); _i++)
            {
                // Check if the requested memory area affects dynamic section _i:
                // - NOT ( (a) requested memory area completely before section _i, OR
                // -       (b) requested memory area completely after section _i )
                // - AND (c) the end address must be equal or higher than start address,
                //   otherwise this section shall be ignored. Reason: Detect and skip
                //   empty linker sections that have __*_END == (__*_START - 1).
                if ( !(   (_arg_adEnd_u32  < AccPr_DynTable[_i].adStart_u32)    // (a)
                       || (arg_adStart_u32 > AccPr_DynTable[_i].adEnd_u32)   )  // (b)
                    && (AccPr_DynTable[_i].adEnd_u32 >= AccPr_DynTable[_i].adStart_u32)  // (c)
                   )
                {
                    //-----------------------------------------
                    //---- Dynamic section _i is affected -----
                    //-----------------------------------------

                    // Check for type of requested access (read or write)
                    if (arg_direction_u8 == ACCPR_ST_READ)
                    {
                        // Read access is requested, now check if development or series ECU
                        if (_isDevECU)
                        {
                            _tempPerm_u16 &= AccPr_DynTable[_i].readProtMaskDev_u16;
                        }
                        else
                        {
                            _tempPerm_u16 &= AccPr_DynTable[_i].readProtMaskSer_u16;
                        }
                    }
                    else
                    {
                        // Write access is requested, now check if development or series ECU
                        if (_isDevECU)
                        {
                            _tempPerm_u16 &= AccPr_DynTable[_i].writeProtMaskDev_u16;
                        }
                        else
                        {
                            _tempPerm_u16 &= AccPr_DynTable[_i].writeProtMaskSer_u16;
                        }
                    }

                    // Check if external function must be called, details:
                    // - (a) there is an external function is configured
                    // - (b) make sure access decision is not already final (denied)
                    if (    (AccPr_DynTable[_i].extFunc_pf != NULL)  // (a)
                        &&  (_tempPerm_u16 != 0x0000) )              // (b)
                    {
                        // Call external function that is configured for dynamic section _i
                        _tempPerm_u16 &= (AccPr_DynTable[_i].extFunc_pf)(arg_adStart_u32, arg_size_u32, arg_direction_u8);
                    }

                    // Check if access decision is already final, i.e. denied
                    if (_tempPerm_u16 == 0x0000)
                    {
                        break;  // leave for loop, no more dynamic sections must be checked
                    }
                }
            }   // for loop over all dynamic sections
        }
#endif

        //-----------------------------------------------------------
        //---- (4) Finally check if access must be granted ----------
        //-----------------------------------------------------------

        if (_tempPerm_u16 != 0x0000)
        {
            _stRetVal_u16 = ACCPR_OK_DU16;
        }
    }

    return _stRetVal_u16;
}
