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

#ifndef RBA_REG_REGS_JDP_DEV4_C2_H
#define RBA_REG_REGS_JDP_DEV4_C2_H

/**
 ***************************************************************************************************
 * \moduledescription
 *               Headerfile which includes all register definitions
 *
 * \scope           INTERN
 ***************************************************************************************************
*/

#include "rba_Reg_amu_jdp_dev4_c2.h"
#include "rba_Reg_c3_jdp_dev4_c2.h"
#include "rba_Reg_cmu_jdp_dev4_c2.h"
#include "rba_Reg_crc_jdp_dev4_c2.h"
#include "rba_Reg_dcr_jdp_dev4_c2.h"
#include "rba_Reg_dmamux_jdp_dev4_c2.h"
#include "rba_Reg_dma_jdp_dev4_c2.h"
#include "rba_Reg_dspi_jdp_dev4_c2.h"
#include "rba_Reg_dts_jdp_dev4_c2.h"
#include "rba_Reg_dwpu_jdp_dev4_c2.h"
#include "rba_Reg_ebi_jdp_dev4_c2.h"
#include "rba_Reg_fccu_jdp_dev4_c2.h"
#include "rba_Reg_fec_jdp_dev4_c2.h"
#include "rba_Reg_flash_jdp_dev4_c2.h"
#include "rba_Reg_fr_jdp_dev4_c2.h"
#include "rba_Reg_gtm_jdp_dev4_c2.h"
#include "rba_Reg_hsbi_jdp_dev4_c2.h"
#include "rba_Reg_hsm2host_jdp_dev4_c2.h"
#include "rba_Reg_hsm_jdp_dev4_c2.h"
#include "rba_Reg_i2c_jdp_dev4_c2.h"
#include "rba_Reg_ima_jdp_dev4_c2.h"
#include "rba_Reg_intc_jdp_dev4_c2.h"
#include "rba_Reg_ircosc_jdp_dev4_c2.h"
#include "rba_Reg_jdc_jdp_dev4_c2.h"
#include "rba_Reg_jtagm_jdp_dev4_c2.h"
#include "rba_Reg_lfast_jdp_dev4_c2.h"
#include "rba_Reg_linflexd0_jdp_dev4_c2.h"
#include "rba_Reg_linflexd_jdp_dev4_c2.h"
#include "rba_Reg_mcan_jdp_dev4_c2.h"
#include "rba_Reg_mc_cgm_jdp_dev4_c2.h"
#include "rba_Reg_mc_me_jdp_dev4_c2.h"
#include "rba_Reg_mc_pcu_jdp_dev4_c2.h"
#include "rba_Reg_mc_rgm_jdp_dev4_c2.h"
#include "rba_Reg_memu_jdp_dev4_c2.h"
#include "rba_Reg_pass_jdp_dev4_c2.h"
#include "rba_Reg_pbridge_jdp_dev4_c2.h"
#include "rba_Reg_pcm_jdp_dev4_c2.h"
#include "rba_Reg_pflash_jdp_dev4_c2.h"
#include "rba_Reg_pit0_jdp_dev4_c2.h"
#include "rba_Reg_pit1_jdp_dev4_c2.h"
#include "rba_Reg_pit_hsm_jdp_dev4_c2.h"
#include "rba_Reg_plldig_jdp_dev4_c2.h"
#include "rba_Reg_pmcdig_jdp_dev4_c2.h"
#include "rba_Reg_pram_jdp_dev4_c2.h"
#include "rba_Reg_psi5s_jdp_dev4_c2.h"
#include "rba_Reg_psi5_jdp_dev4_c2.h"
#include "rba_Reg_rcosc_jdp_dev4_c2.h"
#include "rba_Reg_reg_prot_jdp_dev4_c2.h"
#include "rba_Reg_saradc_jdp_dev4_c2.h"
#include "rba_Reg_sdadc_jdp_dev4_c2.h"
#include "rba_Reg_sema42_jdp_dev4_c2.h"
#include "rba_Reg_sipi_jdp_dev4_c2.h"
#include "rba_Reg_siul2_jdp_dev4_c2.h"
#include "rba_Reg_smpu_jdp_dev4_c2.h"
#include "rba_Reg_spr_jdp_dev4_c2.h"
#include "rba_Reg_srx_jdp_dev4_c2.h"
#include "rba_Reg_sscm_jdp_dev4_c2.h"
#include "rba_Reg_stcu2_jdp_dev4_c2.h"
#include "rba_Reg_stm_jdp_dev4_c2.h"
#include "rba_Reg_swt_jdp_dev4_c2.h"
#include "rba_Reg_tdm_jdp_dev4_c2.h"
#include "rba_Reg_ttcan_jdp_dev4_c2.h"
#include "rba_Reg_wkpu_jdp_dev4_c2.h"
#include "rba_Reg_xbar_jdp_dev4_c2.h"
#include "rba_Reg_xbic_jdp_dev4_c2.h"
#include "rba_Reg_xosc_jdp_dev4_c2.h"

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
