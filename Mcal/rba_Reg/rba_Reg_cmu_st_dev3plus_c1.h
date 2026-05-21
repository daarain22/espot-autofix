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

#ifndef RBA_CMU_ST_DEV3PLUS_C1_H
#define RBA_CMU_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CMU_SENT on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CSR;                                             //[0xFBFB0200] : CMU Control Status Register
    volatile uint32 FDR;                                             //[0xFBFB0204] : CMU Frequency Display Register. Only for CMU_PLL0
    volatile uint32 HFREFR;                                          //[0xFBFB0208] : CMU High Frequency Reference Register CLKMN1
    volatile uint32 LFREFR;                                          //[0xFBFB020C] : CMU Low Frequency Reference Register CLKMN1
    volatile uint32 ISR;                                             //[0xFBFB0210] : CMU Interrupt Status Register
    volatile uint32 RESERVED0[1];                                    //[0xF7FB0214...0xF7FB0217] : reserved space
    volatile uint32 MDR;                                             //[0xF7FB0218] : CMU Measurement Duration Register. Only for CMU_PLL0
} rba_Reg_CMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CMU_tst CMU_CORE_XBAR_BD RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_ECTU         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_EMIOS        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_FBRIDGE      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_GTM          RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_HPBM         RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PBRIDGE      RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PLL0_XOSC_IRCOSC RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_1US     RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_F125    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_PSI5_F189    RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_ADCSAR       RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_ADCSD        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CMU_tst CMU_SENT         RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* Only for PLL0 */
/* RBA_REG_CMU_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_CSR_CKSEL1_POS                                         RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_CSR_CKSEL1_LEN                                         RBA_REG_CMU_UL(2)

/* Only for PLL0 */
/* RBA_REG_CMU_CSR_SFM (RW) */
#define RBA_REG_CMU_CSR_SFM_POS                                            RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_CSR_SFM_LEN                                            RBA_REG_CMU_UL(1)

/* Only for PLL0 */
/* RBA_REG_CMU_FDR_FD (RO) */
#define RBA_REG_CMU_FDR_FD_POS                                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FDR_FD_LEN                                             RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_HFREFR_HFREF_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HFREFR_HFREF_LEN                                       RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_CLFREFR_LFREF_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CLFREFR_LFREF_LEN                                      RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ISR_OLRI (W1C) */
#define RBA_REG_CMU_ISR_OLRI_POS                                           RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ISR_OLRI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FLLI (W1C) */
#define RBA_REG_CMU_ISR_FLLI_POS                                           RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ISR_FLLI_LEN                                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ISR_FHHI (W1C) */
#define RBA_REG_CMU_ISR_FHHI_POS                                           RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_ISR_FHHI_LEN                                           RBA_REG_CMU_UL(1)

/* Only for PLL0 */
/* RBA_REG_CMU_MDR_MD (RW) */
#define RBA_REG_CMU_MDR_MD_POS                                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_MDR_MD_LEN                                             RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_CORE_XBAR_BD_CSR_CME (RW) */
#define RBA_REG_CMU_CORE_XBAR_BD_CSR_CME_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_XBAR_BD_CSR_CME_LEN                               RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CORE_XBAR_BD_CSR_RCDIV (RW) */
#define RBA_REG_CMU_CORE_XBAR_BD_CSR_RCDIV_POS                             RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CORE_XBAR_BD_CSR_RCDIV_LEN                             RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_CORE_XBAR_BD_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_CORE_XBAR_BD_HFREFR_HFREF_POS                          RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_XBAR_BD_HFREFR_HFREF_LEN                          RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CORE_XBAR_BD_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_CORE_XBAR_BD_CLFREFR_LFREF_POS                         RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_CORE_XBAR_BD_CLFREFR_LFREF_LEN                         RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_CORE_XBAR_BD_ISR_FLLI (W1C) */
#define RBA_REG_CMU_CORE_XBAR_BD_ISR_FLLI_POS                              RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_CORE_XBAR_BD_ISR_FLLI_LEN                              RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_CORE_XBAR_BD_ISR_FHHI (W1C) */
#define RBA_REG_CMU_CORE_XBAR_BD_ISR_FHHI_POS                              RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_CORE_XBAR_BD_ISR_FHHI_LEN                              RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ECTU_CSR_CME (RW) */
#define RBA_REG_CMU_ECTU_CSR_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ECTU_CSR_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ECTU_CSR_RCDIV (RW) */
#define RBA_REG_CMU_ECTU_CSR_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ECTU_CSR_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_ECTU_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_ECTU_HFREFR_HFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ECTU_HFREFR_HFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ECTU_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_ECTU_CLFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_ECTU_CLFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_ECTU_ISR_FLLI (W1C) */
#define RBA_REG_CMU_ECTU_ISR_FLLI_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_ECTU_ISR_FLLI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_ECTU_ISR_FHHI (W1C) */
#define RBA_REG_CMU_ECTU_ISR_FHHI_POS                                      RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_ECTU_ISR_FHHI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_EMIOS_CSR_CME (RW) */
#define RBA_REG_CMU_EMIOS_CSR_CME_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_EMIOS_CSR_CME_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_EMIOS_CSR_RCDIV (RW) */
#define RBA_REG_CMU_EMIOS_CSR_RCDIV_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_EMIOS_CSR_RCDIV_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_EMIOS_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_EMIOS_HFREFR_HFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_EMIOS_HFREFR_HFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_EMIOS_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_EMIOS_CLFREFR_LFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_EMIOS_CLFREFR_LFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_EMIOS_ISR_FLLI (W1C) */
#define RBA_REG_CMU_EMIOS_ISR_FLLI_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_EMIOS_ISR_FLLI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_EMIOS_ISR_FHHI (W1C) */
#define RBA_REG_CMU_EMIOS_ISR_FHHI_POS                                     RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_EMIOS_ISR_FHHI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FBRIDGE_CSR_CME (RW) */
#define RBA_REG_CMU_FBRIDGE_CSR_CME_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FBRIDGE_CSR_CME_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FBRIDGE_CSR_RCDIV (RW) */
#define RBA_REG_CMU_FBRIDGE_CSR_RCDIV_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_FBRIDGE_CSR_RCDIV_LEN                                  RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_FBRIDGE_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_FBRIDGE_HFREFR_HFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FBRIDGE_HFREFR_HFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_FBRIDGE_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_FBRIDGE_CLFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_FBRIDGE_CLFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_FBRIDGE_ISR_FLLI (W1C) */
#define RBA_REG_CMU_FBRIDGE_ISR_FLLI_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_FBRIDGE_ISR_FLLI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_FBRIDGE_ISR_FHHI (W1C) */
#define RBA_REG_CMU_FBRIDGE_ISR_FHHI_POS                                   RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_FBRIDGE_ISR_FHHI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_GTM_CSR_CME (RW) */
#define RBA_REG_CMU_GTM_CSR_CME_POS                                        RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_GTM_CSR_CME_LEN                                        RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_GTM_CSR_RCDIV (RW) */
#define RBA_REG_CMU_GTM_CSR_RCDIV_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_GTM_CSR_RCDIV_LEN                                      RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_GTM_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_GTM_HFREFR_HFREF_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_GTM_HFREFR_HFREF_LEN                                   RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_GTM_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_GTM_CLFREFR_LFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_GTM_CLFREFR_LFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_GTM_ISR_FLLI (W1C) */
#define RBA_REG_CMU_GTM_ISR_FLLI_POS                                       RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_GTM_ISR_FLLI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_GTM_ISR_FHHI (W1C) */
#define RBA_REG_CMU_GTM_ISR_FHHI_POS                                       RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_GTM_ISR_FHHI_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F125_CSR_CME (RW) */
#define RBA_REG_CMU_PSI5_F125_CSR_CME_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F125_CSR_CME_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F125_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PSI5_F125_CSR_RCDIV_POS                                RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_F125_CSR_RCDIV_LEN                                RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PSI5_F125_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PSI5_F125_HFREFR_HFREF_POS                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F125_HFREFR_HFREF_LEN                             RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_F125_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PSI5_F125_CLFREFR_LFREF_POS                            RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F125_CLFREFR_LFREF_LEN                            RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_F125_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PSI5_F125_ISR_FLLI_POS                                 RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_F125_ISR_FLLI_LEN                                 RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F125_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PSI5_F125_ISR_FHHI_POS                                 RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PSI5_F125_ISR_FHHI_LEN                                 RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_1US_CSR_CME (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_CME_POS                                   RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_CSR_CME_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_1US_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PSI5_1US_CSR_RCDIV_POS                                 RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_1US_CSR_RCDIV_LEN                                 RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PSI5_1US_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PSI5_1US_HFREFR_HFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_HFREFR_HFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_1US_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PSI5_1US_CLFREFR_LFREF_POS                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_1US_CLFREFR_LFREF_LEN                             RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_1US_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PSI5_1US_ISR_FLLI_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_1US_ISR_FLLI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_1US_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PSI5_1US_ISR_FHHI_POS                                  RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PSI5_1US_ISR_FHHI_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F189_CSR_CME (RW) */
#define RBA_REG_CMU_PSI5_F189_CSR_CME_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F189_CSR_CME_LEN                                  RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F189_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PSI5_F189_CSR_RCDIV_POS                                RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_F189_CSR_RCDIV_LEN                                RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PSI5_F189_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PSI5_F189_HFREFR_HFREF_POS                             RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F189_HFREFR_HFREF_LEN                             RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_F189_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PSI5_F189_CLFREFR_LFREF_POS                            RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PSI5_F189_CLFREFR_LFREF_LEN                            RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PSI5_F189_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PSI5_F189_ISR_FLLI_POS                                 RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PSI5_F189_ISR_FLLI_LEN                                 RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PSI5_F189_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PSI5_F189_ISR_FHHI_POS                                 RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PSI5_F189_ISR_FHHI_LEN                                 RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CME (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CME_POS                           RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CME_LEN                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_RCDIV_POS                         RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_RCDIV_LEN                         RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CKSEL1 (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CKSEL1_POS                        RBA_REG_CMU_UL(8)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_CKSEL1_LEN                        RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_SFM (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_SFM_POS                           RBA_REG_CMU_UL(23)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CSR_SFM_LEN                           RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_FDR_FD (RO) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_FDR_FD_POS                            RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_FDR_FD_LEN                            RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_HFREFR_HFREF_POS                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_HFREFR_HFREF_LEN                      RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CLFREFR_LFREF_POS                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_CLFREFR_LFREF_LEN                     RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_OLRI (W1C) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_OLRI_POS                          RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_OLRI_LEN                          RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FLLI_POS                          RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FLLI_LEN                          RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FHHI_POS                          RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_ISR_FHHI_LEN                          RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PLL0_XOSC_IRCOSC_MDR_MD (RW) */
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_MDR_MD_POS                            RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PLL0_XOSC_IRCOSC_MDR_MD_LEN                            RBA_REG_CMU_UL(20)

/* RBA_REG_CMU_SARADC_CSR_CME (RW) */
#define RBA_REG_CMU_SARADC_CSR_CME_POS                                     RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SARADC_CSR_CME_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SARADC_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SARADC_CSR_RCDIV_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SARADC_CSR_RCDIV_LEN                                   RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_SARADC_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SARADC_HFREFR_HFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SARADC_HFREFR_HFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SARADC_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SARADC_CLFREFR_LFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SARADC_CLFREFR_LFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SARADC_ISR_FLLI (W1C) */
#define RBA_REG_CMU_SARADC_ISR_FLLI_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SARADC_ISR_FLLI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SARADC_ISR_FHHI (W1C) */
#define RBA_REG_CMU_SARADC_ISR_FHHI_POS                                    RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SARADC_ISR_FHHI_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SDADC_CSR_CME (RW) */
#define RBA_REG_CMU_SDADC_CSR_CME_POS                                      RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SDADC_CSR_CME_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SDADC_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SDADC_CSR_RCDIV_POS                                    RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SDADC_CSR_RCDIV_LEN                                    RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_SDADC_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SDADC_HFREFR_HFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SDADC_HFREFR_HFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SDADC_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SDADC_CLFREFR_LFREF_POS                                RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SDADC_CLFREFR_LFREF_LEN                                RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SDADC_ISR_FLLI (W1C) */
#define RBA_REG_CMU_SDADC_ISR_FLLI_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SDADC_ISR_FLLI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SDADC_ISR_FHHI (W1C) */
#define RBA_REG_CMU_SDADC_ISR_FHHI_POS                                     RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SDADC_ISR_FHHI_LEN                                     RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PBRIDGE_CSR_CME (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_CME_POS                                    RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_CSR_CME_LEN                                    RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PBRIDGE_CSR_RCDIV (RW) */
#define RBA_REG_CMU_PBRIDGE_CSR_RCDIV_POS                                  RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PBRIDGE_CSR_RCDIV_LEN                                  RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_PBRIDGE_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_PBRIDGE_HFREFR_HFREF_POS                               RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_HFREFR_HFREF_LEN                               RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PBRIDGE_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_PBRIDGE_CLFREFR_LFREF_POS                              RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_PBRIDGE_CLFREFR_LFREF_LEN                              RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_PBRIDGE_ISR_FLLI (W1C) */
#define RBA_REG_CMU_PBRIDGE_ISR_FLLI_POS                                   RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_PBRIDGE_ISR_FLLI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_PBRIDGE_ISR_FHHI (W1C) */
#define RBA_REG_CMU_PBRIDGE_ISR_FHHI_POS                                   RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_PBRIDGE_ISR_FHHI_LEN                                   RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_HPBM_CSR_CME (RW) */
#define RBA_REG_CMU_HPBM_CSR_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HPBM_CSR_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_HPBM_CSR_RCDIV (RW) */
#define RBA_REG_CMU_HPBM_CSR_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_HPBM_CSR_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_HPBM_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_HPBM_HFREFR_HFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HPBM_HFREFR_HFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_HPBM_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_HPBM_CLFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_HPBM_CLFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_HPBM_ISR_FLLI (W1C) */
#define RBA_REG_CMU_HPBM_ISR_FLLI_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_HPBM_ISR_FLLI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_HPBM_ISR_FHHI (W1C) */
#define RBA_REG_CMU_HPBM_ISR_FHHI_POS                                      RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_HPBM_ISR_FHHI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SENT_CSR_CME (RW) */
#define RBA_REG_CMU_SENT_CSR_CME_POS                                       RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_CSR_CME_LEN                                       RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SENT_CSR_RCDIV (RW) */
#define RBA_REG_CMU_SENT_CSR_RCDIV_POS                                     RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SENT_CSR_RCDIV_LEN                                     RBA_REG_CMU_UL(2)

/* RBA_REG_CMU_SENT_HFREFR_HFREF (RW) */
#define RBA_REG_CMU_SENT_HFREFR_HFREF_POS                                  RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_HFREFR_HFREF_LEN                                  RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SENT_CLFREFR_LFREF (RW) */
#define RBA_REG_CMU_SENT_CLFREFR_LFREF_POS                                 RBA_REG_CMU_UL(0)
#define RBA_REG_CMU_SENT_CLFREFR_LFREF_LEN                                 RBA_REG_CMU_UL(12)

/* RBA_REG_CMU_SENT_ISR_FLLI (W1C) */
#define RBA_REG_CMU_SENT_ISR_FLLI_POS                                      RBA_REG_CMU_UL(1)
#define RBA_REG_CMU_SENT_ISR_FLLI_LEN                                      RBA_REG_CMU_UL(1)

/* RBA_REG_CMU_SENT_ISR_FHHI (W1C) */
#define RBA_REG_CMU_SENT_ISR_FHHI_POS                                      RBA_REG_CMU_UL(2)
#define RBA_REG_CMU_SENT_ISR_FHHI_LEN                                      RBA_REG_CMU_UL(1)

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
