/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_CMU_JDP_DEV2_H
#define RBA_CMU_JDP_DEV2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CMU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CSR;                                             //[0xFBFB0440] : CMU Control Status Register
    volatile uint32 FDR;                                             //[0xFBFB0444] : Frequency Display Register
    volatile uint32 HFREFR;                                          //[0xFBFB0448] : High Frequency Reference Register
    volatile uint32 LFREFR;                                          //[0xFBFB044C] : Low Frequency Reference Register
    volatile uint32 ISR;                                             //[0xFBFB0450] : CMU Interrupt Status Register
    volatile uint32 RESERVED0[1];                                    //[0xFBFB0454...0xFBFB0457] : reserved space
    volatile uint32 MDR;                                             //[0xFBFB0458] : CMU Measurement Duration Register
} rba_Reg_CMU_tst;

/* Compatibility */
#define CLFREFR LFREFR

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_CMU_tst CMU_FXBAR        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_SXBAR        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PBRIDGE      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PER          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_ADCSD        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_ADCSAR       RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_SENT         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_F189    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_F125    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_1US     RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PLL          RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_CSR_CME_POS                                            RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CSR_CME_LEN                                            RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_CSR_RCDIV_POS                                          RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CSR_RCDIV_LEN                                          RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_CSR_CKSEL1_POS                                         RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_CSR_CKSEL1_LEN                                         RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_CSR_SFM_POS                                            RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_CSR_SFM_LEN                                            RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_FDR_FD_POS                                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FDR_FD_LEN                                             RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_HFREFR_HFREF_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HFREFR_HFREF_LEN                                       RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_CLFREFR_LFREF_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CLFREFR_LFREF_LEN                                      RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_ISR_OLRI_POS                                           RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ISR_OLRI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_ISR_FLLI_POS                                           RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ISR_FLLI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_ISR_FHHI_POS                                           RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_ISR_FHHI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_ISR_FLCI_POS                                           RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_ISR_FLCI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_MDR_MD_POS                                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_MDR_MD_LEN                                             RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_ADCSAR_CSR_CME_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_CSR_CME_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_ADCSAR_CSR_RCDIV_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ADCSAR_CSR_RCDIV_LEN                                   RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_ADCSAR_CSR_CKSEL1_POS                                  RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_ADCSAR_CSR_CKSEL1_LEN                                  RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_ADCSAR_CSR_SFM_POS                                     RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_ADCSAR_CSR_SFM_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_ADCSAR_FDR_FD_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_FDR_FD_LEN                                      RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_ADCSAR_HFREFR_HFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_HFREFR_HFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_ADCSAR_CLFREFR_LFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_CLFREFR_LFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_ADCSAR_ISR_OLRI_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_ISR_OLRI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_ADCSAR_ISR_FLLI_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ADCSAR_ISR_FLLI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_ADCSAR_ISR_FHHI_POS                                    RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_ADCSAR_ISR_FHHI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_ADCSAR_ISR_FLCI_POS                                    RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_ADCSAR_ISR_FLCI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_ADCSAR_MDR_MD_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_MDR_MD_LEN                                      RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_HSM_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_HSM_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_HSM_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_HSM_CSR_CKSEL1_POS                                     RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_HSM_CSR_CKSEL1_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_HSM_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_HSM_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_HSM_FDR_FD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_FDR_FD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_HSM_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_HSM_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_HSM_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_HSM_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_HSM_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_HSM_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_HSM_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_HSM_ISR_FLCI_POS                                       RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_HSM_ISR_FLCI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_HSM_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMUPSI5_F189_CSR_CME_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_CSR_CME_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMUPSI5_F189_CSR_RCDIV_POS                                 RBA_REG_CMU_UL(1)
#define RBA_REG_CMUPSI5_F189_CSR_RCDIV_LEN                                 RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMUPSI5_F189_CSR_CKSEL1_POS                                RBA_REG_CMU_UL(8)
#define RBA_REG_CMUPSI5_F189_CSR_CKSEL1_LEN                                RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMUPSI5_F189_CSR_SFM_POS                                   RBA_REG_CMU_UL(23)
#define RBA_REG_CMUPSI5_F189_CSR_SFM_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMUPSI5_F189_FDR_FD_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_FDR_FD_LEN                                    RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMUPSI5_F189_HFREFR_HFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_HFREFR_HFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMUPSI5_F189_CLFREFR_LFREF_POS                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_CLFREFR_LFREF_LEN                             RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMUPSI5_F189_ISR_OLRI_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_ISR_OLRI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMUPSI5_F189_ISR_FLLI_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMUPSI5_F189_ISR_FLLI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMUPSI5_F189_ISR_FHHI_POS                                  RBA_REG_CMU_UL(2)
#define RBA_REG_CMUPSI5_F189_ISR_FHHI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMUPSI5_F189_ISR_FLCI_POS                                  RBA_REG_CMU_UL(3)
#define RBA_REG_CMUPSI5_F189_ISR_FLCI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMUPSI5_F189_MDR_MD_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_MDR_MD_LEN                                    RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_FLEXRAY_CSR_CME_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_CSR_CME_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_FLEXRAY_CSR_RCDIV_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_FLEXRAY_CSR_RCDIV_LEN                                  RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_FLEXRAY_CSR_CKSEL1_POS                                 RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_FLEXRAY_CSR_CKSEL1_LEN                                 RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_FLEXRAY_CSR_SFM_POS                                    RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_FLEXRAY_CSR_SFM_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_FLEXRAY_FDR_FD_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_FDR_FD_LEN                                     RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_FLEXRAY_HFREFR_HFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_HFREFR_HFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_FLEXRAY_CLFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_CLFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_FLEXRAY_ISR_OLRI_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_ISR_OLRI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_FLEXRAY_ISR_FLLI_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_FLEXRAY_ISR_FLLI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_FLEXRAY_ISR_FHHI_POS                                   RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_FLEXRAY_ISR_FHHI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_FLEXRAY_ISR_FLCI_POS                                   RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_FLEXRAY_ISR_FLCI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_FLEXRAY_MDR_MD_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_MDR_MD_LEN                                     RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_SXBAR_CSR_CME_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_CSR_CME_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SXBAR_CSR_RCDIV_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SXBAR_CSR_RCDIV_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_SXBAR_CSR_CKSEL1_POS                                   RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_SXBAR_CSR_CKSEL1_LEN                                   RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_SXBAR_CSR_SFM_POS                                      RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_SXBAR_CSR_SFM_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_SXBAR_FDR_FD_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_FDR_FD_LEN                                       RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SXBAR_HFREFR_HFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_HFREFR_HFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SXBAR_CLFREFR_LFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_CLFREFR_LFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_SXBAR_ISR_OLRI_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_ISR_OLRI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_SXBAR_ISR_FLLI_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SXBAR_ISR_FLLI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_SXBAR_ISR_FHHI_POS                                     RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SXBAR_ISR_FHHI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_SXBAR_ISR_FLCI_POS                                     RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_SXBAR_ISR_FLCI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_SXBAR_MDR_MD_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_MDR_MD_LEN                                       RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_CAN_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_CAN_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CAN_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_CAN_CSR_CKSEL1_POS                                     RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_CAN_CSR_CKSEL1_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_CAN_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_CAN_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_CAN_FDR_FD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_FDR_FD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_CAN_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_CAN_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_CAN_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_CAN_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CAN_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_CAN_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_CAN_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_CAN_ISR_FLCI_POS                                       RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_CAN_ISR_FLCI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_CAN_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_SYS_CSR_CME (RW) */
#define RBA_REG_CMU_SYS_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SYS_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SYS_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_SYS_CSR_CKSEL1_POS                                     RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_SYS_CSR_CKSEL1_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_SYS_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_SYS_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_SYS_FDR_FD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_FDR_FD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SYS_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SYS_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_SYS_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_SYS_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SYS_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_SYS_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SYS_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_SYS_ISR_FLCI_POS                                       RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_SYS_ISR_FLCI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_SYS_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_CORE_CSR_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_CSR_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_CORE_CSR_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CORE_CSR_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_CORE_CSR_CKSEL1_POS                                    RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_CORE_CSR_CKSEL1_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_CORE_CSR_SFM_POS                                       RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_CORE_CSR_SFM_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_CORE_FDR_FD_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_FDR_FD_LEN                                        RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_CORE_HFREFR_HFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_HFREFR_HFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_CORE_CLFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_CLFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_CORE_ISR_OLRI_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_ISR_OLRI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_CORE_ISR_FLLI_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CORE_ISR_FLLI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_CORE_ISR_FHHI_POS                                      RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_CORE_ISR_FHHI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_CORE_ISR_FLCI_POS                                      RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_CORE_ISR_FLCI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_CORE_MDR_MD_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_MDR_MD_LEN                                        RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_PER_CSR_SFM (RW) */
#define RBA_REG_CMU_PER_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PER_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR1_CME (RW) */
#define RBA_REG_CMU_PER_CSR1_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PER_CSR1_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR1_RCDIV (RW) */
#define RBA_REG_CMU_PER_CSR1_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PER_CSR1_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR1_CKSEL1 (RW) */
#define RBA_REG_CMU_PER_CSR1_CKSEL1_POS                                    RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PER_CSR1_CKSEL1_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR1_SFM (RW) */
#define RBA_REG_CMU_PER_CSR1_SFM_POS                                       RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PER_CSR1_SFM_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR2_CME (RW) */
#define RBA_REG_CMU_PER_CSR2_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PER_CSR2_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR2_RCDIV (RW) */
#define RBA_REG_CMU_PER_CSR2_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PER_CSR2_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR2_CKSEL1 (RW) */
#define RBA_REG_CMU_PER_CSR2_CKSEL1_POS                                    RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PER_CSR2_CKSEL1_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR2_SFM (RW) */
#define RBA_REG_CMU_PER_CSR2_SFM_POS                                       RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PER_CSR2_SFM_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR3_CME (RW) */
#define RBA_REG_CMU_PER_CSR3_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PER_CSR3_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_CSR3_RCDIV (RW) */
#define RBA_REG_CMU_PER_CSR3_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PER_CSR3_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR3_CKSEL1 (RW) */
#define RBA_REG_CMU_PER_CSR3_CKSEL1_POS                                    RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PER_CSR3_CKSEL1_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PER_CSR3_SFM (RW) */
#define RBA_REG_CMU_PER_CSR3_SFM_POS                                       RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PER_CSR3_SFM_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_ISR_OLRI (RW) */
#define RBA_REG_CMU_PER_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PER_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_ISR_FLLI (RW) */
#define RBA_REG_CMU_PER_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PER_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_ISR_FHHI (RW) */
#define RBA_REG_CMU_PER_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PER_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_ISR_FLCI (RW) */
#define RBA_REG_CMU_PER_ISR_FLCI_POS                                       RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_PER_ISR_FLCI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PER_MDR_MD (RW) */
#define RBA_REG_CMU_PER_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PER_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_CME_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_CSR_CME_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_RCDIV_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PBRIDGE_CSR_RCDIV_LEN                                  RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_CKSEL1_POS                                 RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PBRIDGE_CSR_CKSEL1_LEN                                 RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_SFM_POS                                    RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PBRIDGE_CSR_SFM_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_PBRIDGE_FDR_FD_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_FDR_FD_LEN                                     RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PBRIDGE_HFREFR_HFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_HFREFR_HFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PBRIDGE_CLFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_CLFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_PBRIDGE_ISR_OLRI_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_ISR_OLRI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_PBRIDGE_ISR_FLLI_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PBRIDGE_ISR_FLLI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_PBRIDGE_ISR_FHHI_POS                                   RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PBRIDGE_ISR_FHHI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_PBRIDGE_ISR_FLCI_POS                                   RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_PBRIDGE_ISR_FLCI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_PBRIDGE_MDR_MD_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_MDR_MD_LEN                                     RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_CME_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_CSR_CME_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_RCDIV_POS                                 RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_1US_CSR_RCDIV_LEN                                 RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_CKSEL1_POS                                RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PSI5_1US_CSR_CKSEL1_LEN                                RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_SFM_POS                                   RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PSI5_1US_CSR_SFM_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_PSI5_1US_FDR_FD_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_FDR_FD_LEN                                    RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PSI5_1US_HFREFR_HFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_HFREFR_HFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PSI5_1US_CLFREFR_LFREF_POS                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_CLFREFR_LFREF_LEN                             RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_PSI5_1US_ISR_OLRI_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_ISR_OLRI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_PSI5_1US_ISR_FLLI_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_1US_ISR_FLLI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_PSI5_1US_ISR_FHHI_POS                                  RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PSI5_1US_ISR_FHHI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_PSI5_1US_ISR_FLCI_POS                                  RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_PSI5_1US_ISR_FLCI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_PSI5_1US_MDR_MD_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_MDR_MD_LEN                                    RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_ADCSD_CSR_CME_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_CSR_CME_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_ADCSD_CSR_RCDIV_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ADCSD_CSR_RCDIV_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_ADCSD_CSR_CKSEL1_POS                                   RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_ADCSD_CSR_CKSEL1_LEN                                   RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_ADCSD_CSR_SFM_POS                                      RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_ADCSD_CSR_SFM_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_ADCSD_FDR_FD_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_FDR_FD_LEN                                       RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_ADCSD_HFREFR_HFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_HFREFR_HFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_ADCSD_CLFREFR_LFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_CLFREFR_LFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_ADCSD_ISR_OLRI_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_ISR_OLRI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_ADCSD_ISR_FLLI_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ADCSD_ISR_FLLI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_ADCSD_ISR_FHHI_POS                                     RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_ADCSD_ISR_FHHI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_ADCSD_ISR_FLCI_POS                                     RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_ADCSD_ISR_FLCI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_ADCSD_MDR_MD_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_MDR_MD_LEN                                       RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_IOP_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_IOP_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_IOP_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_IOP_CSR_CKSEL1_POS                                     RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_IOP_CSR_CKSEL1_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_IOP_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_IOP_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_IOP_FDR_FD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_FDR_FD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_IOP_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_IOP_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_IOP_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_IOP_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_IOP_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_IOP_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_IOP_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_IOP_ISR_FLCI_POS                                       RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_IOP_ISR_FLCI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_IOP_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CSR_CME (RW) */
#define RBA_REG_CMU_SENT_CSR_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_CSR_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SENT_CSR_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SENT_CSR_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_SENT_CSR_CKSEL1_POS                                    RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_SENT_CSR_CKSEL1_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_SENT_CSR_SFM_POS                                       RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_SENT_CSR_SFM_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FDR_FD (R) */
#define RBA_REG_CMU_SENT_FDR_FD_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_FDR_FD_LEN                                        RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SENT_HFREFR_HFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_HFREFR_HFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SENT_CLFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_CLFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (RW) */
#define RBA_REG_CMU_SENT_ISR_OLRI_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_ISR_OLRI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (RW) */
#define RBA_REG_CMU_SENT_ISR_FLLI_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SENT_ISR_FLLI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (RW) */
#define RBA_REG_CMU_SENT_ISR_FHHI_POS                                      RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SENT_ISR_FHHI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLCI (RW) */
#define RBA_REG_CMU_SENT_ISR_FLCI_POS                                      RBA_REG_CMU_UL(3)
#define RBA_REG_CMU_SENT_ISR_FLCI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_SENT_MDR_MD_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_MDR_MD_LEN                                        RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_PLL_CSR_CME (RW) */
#define RBA_REG_CMU_PLL_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PLL_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PLL_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PLL_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_PLL_CSR_CKSEL1_POS                                     RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PLL_CSR_CKSEL1_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PLL_CSR_SFM (RW) */
#define RBA_REG_CMU_PLL_CSR_SFM_POS                                        RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PLL_CSR_SFM_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL_FDR_FD (RO) */
#define RBA_REG_CMU_PLL_FDR_FD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_FDR_FD_LEN                                         RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_PLL_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PLL_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PLL_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_PLL_LFREFR_LFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_LFREFR_LFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PLL_ISR_OLRI (W1C) */
#define RBA_REG_CMU_PLL_ISR_OLRI_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_ISR_OLRI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PLL_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PLL_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PLL_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PLL_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL_MDR_MD (RW) */
#define RBA_REG_CMU_PLL_MDR_MD_POS                                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_MDR_MD_LEN                                         RBA_REG_CMU_UL(20)

/* Compatibility macros */

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_LFREFR_LFREF_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_LFREFR_LFREF_LEN                                       RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_ADCSAR_LFREFR_LFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSAR_LFREFR_LFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_HSM_LFREFR_LFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HSM_LFREFR_LFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMUPSI5_F189_LFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMUPSI5_F189_LFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_FLEXRAY_LFREFR_LFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FLEXRAY_LFREFR_LFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_SXBAR_LFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SXBAR_LFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_CAN_LFREFR_LFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CAN_LFREFR_LFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_SYS_LFREFR_LFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SYS_LFREFR_LFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_CORE_LFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_LFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_PBRIDGE_LFREFR_LFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_LFREFR_LFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_PSI5_1US_LFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_LFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_ADCSD_LFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ADCSD_LFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_IOP_LFREFR_LFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_IOP_LFREFR_LFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_LFREFR_LFREF (RW) */
#define RBA_REG_CMU_SENT_LFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_LFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PLL_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PLL_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
