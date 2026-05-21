
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGFSC_TYPES_H
#define RBA_IOSIGFSC_TYPES_H

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/* Type for defining pointer to a post build type */
typedef uint16 rba_IoSigFsc_ConfigType;

/* Diagnosis bits */
enum rba_IoSigFsc_diagBitMasks_en
{
    /*----------------------------------------------------------------------------------------------------*/
    RBA_IOSIGFSC_DIAG_FLT_SCGNDLS       = (0x00000001u),  /* Fault: Short circuit to ground on low-side    */
    RBA_IOSIGFSC_DIAG_FLT_SCGNDHS       = (0x00000002u),  /* Fault: Short circuit to ground on high-side   */
    RBA_IOSIGFSC_DIAG_FLT_UBOOST        = (0x00000002u),  /* Fault: DCDC Boost voltage monitoring          */
    RBA_IOSIGFSC_DIAG_FLT_SCGND         = (0x00000004u),  /* Fault: Short circuit to ground                */
    RBA_IOSIGFSC_DIAG_FLT_SCGNDBANK     = (0x00000004u),  /* Fault: No pin-pointing for SC to GND on bank  */
    RBA_IOSIGFSC_DIAG_FLT_SCHSLS        = (0x00000008u),  /* Fault: Short circuit over load                */

    RBA_IOSIGFSC_DIAG_FLT_SCBATLS       = (0x00000010u),  /* Fault: Short circuit to battery on low-side   */
    RBA_IOSIGFSC_DIAG_FLT_SCBATHS       = (0x00000020u),  /* Fault: Short circuit to battery on high-side  */
    RBA_IOSIGFSC_DIAG_FLT_SCBAT         = (0x00000040u),  /* Fault: Short circuit to battery               */
    RBA_IOSIGFSC_DIAG_FLT_SCBATBANK     = (0x00000040u),  /* Fault: No pin-pointing for SC to BAT on bank  */
    RBA_IOSIGFSC_DIAG_FLT_OL            = (0x00000080u),  /* Fault: Open load                              */

    RBA_IOSIGFSC_DIAG_FLT_PREDIAG       = (0x00000100u),  /* Fault: Pre diagnosis                          */
    RBA_IOSIGFSC_DIAG_FLT_BIASDIAG      = (0x00000100u),  /* Fault: Bias diagnosis                         */
    RBA_IOSIGFSC_DIAG_FLT_AUTODIAG      = (0x00000200u),  /* Fault: Auto diagnosis                         */
    RBA_IOSIGFSC_DIAG_FLT_BOOSTGRAD     = (0x00000400u),  /* Fault: Boost gradient too steep               */
    RBA_IOSIGFSC_DIAG_FLT_LSOFFDIAG     = (0x00000400u),  /* Fault: LS-off diagnosis                       */
    RBA_IOSIGFSC_DIAG_FLT_DCDC          = (0x00000800u),  /* Fault: DCDC over current                      */
    RBA_IOSIGFSC_DIAG_FLT_CURRGOV       = (0x00000800u),  /* Fault: Current governor                       */
    RBA_IOSIGFSC_DIAG_FLT_HSOFFTOUT     = (0x00000800u),  /* Fault: HS-off time-out                        */

    RBA_IOSIGFSC_DIAG_FLT_BOOSTTOUT     = (0x00001000u),  /* Fault: Boost time-out                         */
    RBA_IOSIGFSC_DIAG_FLT_HSONTOUT      = (0x00001000u),  /* Fault: HS-on time-out                         */
    RBA_IOSIGFSC_DIAG_FLT_SPIREQ        = (0x00002000u),  /* Fault: SPI request rejected                   */
    RBA_IOSIGFSC_DIAG_FLT_SPITX         = (0x00004000u),  /* Fault: SPI transmission failed                */


    /*----------------------------------------------------------------------------------------------------*/
    RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS      = (0x00010000u),  /* Tested: Short circuit to ground on low-side   */
    RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS      = (0x00020000u),  /* Tested: Short circuit to ground on high-side  */
    RBA_IOSIGFSC_DIAG_TSTD_UBOOST       = (0x00020000u),  /* Tested: DCDC Boost voltage monitoring         */
    RBA_IOSIGFSC_DIAG_TSTD_SCGND        = (0x00040000u),  /* Tested: Short circuit to ground               */
    RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK    = (0x00040000u),  /* Tested: No pin-pointing for SC to GND on bank */
    RBA_IOSIGFSC_DIAG_TSTD_SCHSLS       = (0x00080000u),  /* Tested: Short circuit over load               */

    RBA_IOSIGFSC_DIAG_TSTD_SCBATLS      = (0x00100000u),  /* Tested: Short circuit to battery on low-side  */
    RBA_IOSIGFSC_DIAG_TSTD_SCBATHS      = (0x00200000u),  /* Tested: Short circuit to battery on high-side */
    RBA_IOSIGFSC_DIAG_TSTD_SCBAT        = (0x00400000u),  /* Tested: Short circuit to battery              */
    RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK    = (0x00400000u),  /* Tested: No pin-pointing for SC to BAT on bank */
    RBA_IOSIGFSC_DIAG_TSTD_OL           = (0x00800000u),  /* Tested: Open load                             */

    RBA_IOSIGFSC_DIAG_TSTD_PREDIAG      = (0x01000000u),  /* Tested: Pre diagnosis                         */
    RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG     = (0x01000000u),  /* Tested: Bias diagnosis                        */
    RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG     = (0x02000000u),  /* Tested: Auto diagnosis                        */
    RBA_IOSIGFSC_DIAG_TSTD_BOOSTGRAD    = (0x04000000u),  /* Tested: Boost gradient too steep              */
    RBA_IOSIGFSC_DIAG_TSTD_LSOFFDIAG    = (0x04000000u),  /* Tested: LS-off diagnosis                      */
    RBA_IOSIGFSC_DIAG_TSTD_DCDC         = (0x08000000u),  /* Tested: DCDC over current                     */
    RBA_IOSIGFSC_DIAG_TSTD_CURRGOV      = (0x08000000u),  /* Tested: Current governor                      */
    RBA_IOSIGFSC_DIAG_TSTD_HSOFFTOUT    = (0x08000000u),  /* Tested: HS-off time-out                       */

    RBA_IOSIGFSC_DIAG_TSTD_BOOSTTOUT    = (0x10000000u),  /* Tested: Boost time-out                        */
    RBA_IOSIGFSC_DIAG_TSTD_HSONTOUT     = (0x10000000u)   /* Tested: HS-on time-out                        */

};

/* Struct for post build data */
typedef struct
{
    const uint8 * hwConfig_cpcau8;
} rba_IoSigFsc_Prv_PbConfig_tst;

#endif

