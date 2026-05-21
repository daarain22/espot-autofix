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
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "accpr_inf.h"
#include "accpr_priv.h"


/*
 ***************************************************************************************************
 * Declaration of data structures
 ***************************************************************************************************
 */

__PRAGMA_USE__accpr__10ms__constant__s32__START

// Declaration of MDG1 AccPr static table, auto-filled by AccPr CONFPROC
AccPr_TableEntry_t const AccPr_StatTable[NUM_STAT_SECTIONS] =
{

	/* Section name(s): RAM2 */
	{
		0x50000000u,			/* start address */
		0x5003BFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): PRAM2 */
	{
		0x50100000u,			/* start address */
		0x50107FFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): RAM1 */
	{
		0x60000000u,			/* start address */
		0x6003BFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): PRAM1 */
	{
		0x60100000u,			/* start address */
		0x60107FFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): RAM0 */
	{
		0x70000000u,			/* start address */
		0x7001DFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): PRAM0 */
	{
		0x70100000u,			/* start address */
		0x70107FFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): BOOTCTRL */
	{
		0x80000020u,			/* start address */
		0x8000BFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): ECUSECUSRV0  HSM0_VECT  HSM0 */
	{
		0x80010000u,			/* start address */
		0x8001BFFFu,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): CB  ASW2 */
	{
		0x8001C000u,			/* start address */
		0x8005FFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): HSM1_VECT  HSM1 */
	{
		0x80060000u,			/* start address */
		0x8007FFFFu,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): ASW0  ASW1  VDS */
	{
		0x80080000u,			/* start address */
		0x8033FFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): DS0 */
	{
		0x80340000u,			/* start address */
		0x803FFFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0xFFFF,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): OLDA */
	{
		0xAFE70000u,			/* start address */
		0xAFE77FFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): SYSRAM */
	{
		0xB0000000u,			/* start address */
		0xB0007FFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	/* Section name(s): EDRAM_FIXCAL  EDRAM_FIXVAR */
	{
		0xBF1F0000u,			/* start address */
		0xBF1FFFFFu,			/* end address */
		0xFFFF,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0xFFFF,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	}


};

#if (NUM_DYN_SECTIONS > 0)
// Declaration of MDG1 AccPr dynamic table, auto-filled by AccPr CONFPROC
AccPr_TableEntry_t const AccPr_DynTable[NUM_DYN_SECTIONS] =
{

	{
		(uint32)&Eep_Ram_s,			/* start address */
		(uint32)&Eep_Ram_s + sizeof(Eep_Ram_s)-1,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&Eep_BlkBuf_au32,			/* start address */
		(uint32)&Eep_BlkBuf_au32 + (EEP_SIZE_BIGGEST_BLOCK+4) - 1,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&Fee_llDataBuf_au32,			/* start address */
		(uint32)&Fee_llDataBuf_au32 + sizeof(Fee_llDataBuf_au32)-1,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&Fee_llPageBuf_au32,			/* start address */
		(uint32)&Fee_llPageBuf_au32 + sizeof(Fee_llPageBuf_au32)-1,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&Fls_dMisalignProgBuffer_u32,			/* start address */
		(uint32)&Fls_dMisalignProgBuffer_u32 + sizeof(Fls_dMisalignProgBuffer_u32)-1,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		RBA_MEMLAY_ECUSECU_FIXRAM_START,			/* start address */
		RBA_MEMLAY_ECUSECU_FIXRAM_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		RBA_MEMLAY_CB_FIXRAM_START,			/* start address */
		RBA_MEMLAY_CB_FIXRAM_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		RBA_MEMLAY_BOOTCTRL_FIXRAM_START,			/* start address */
		RBA_MEMLAY_BOOTCTRL_FIXRAM_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__PROTRAM_SIA_ACCPR_START,			/* start address */
		(uint32)&__PROTRAM_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__BSS_SIA_ACCPR_START,			/* start address */
		(uint32)&__BSS_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__BSS_REINI_SIA_ACCPR_START,			/* start address */
		(uint32)&__BSS_REINI_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__SBSS_SIA_ACCPR_START,			/* start address */
		(uint32)&__SBSS_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__SBSS_REINI_SIA_ACCPR_START,			/* start address */
		(uint32)&__SBSS_REINI_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ZBSS_SIA_ACCPR_START,			/* start address */
		(uint32)&__ZBSS_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ZBSS_REINI_SIA_ACCPR_START,			/* start address */
		(uint32)&__ZBSS_REINI_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ENVRAM_SIA_ACCPR_START,			/* start address */
		(uint32)&__ENVRAM_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__PORSTRAM_SIA_ACCPR_START,			/* start address */
		(uint32)&__PORSTRAM_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__DATA_SIA_ACCPR_START,			/* start address */
		(uint32)&__DATA_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__SDATA_SIA_ACCPR_START,			/* start address */
		(uint32)&__SDATA_SIA_ACCPR_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_STACK0_START,			/* start address */
		(uint32)&__ASW_STACK0_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_STACK1_START,			/* start address */
		(uint32)&__ASW_STACK1_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_STACK2_START,			/* start address */
		(uint32)&__ASW_STACK2_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_CSA0_START,			/* start address */
		(uint32)&__ASW_CSA0_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_CSA1_START,			/* start address */
		(uint32)&__ASW_CSA1_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	},
	{
		(uint32)&__ASW_CSA2_START,			/* start address */
		(uint32)&__ASW_CSA2_END,			/* end address */
		0x0000,			/* read protection mask for development ECU */
		0x0000,			/* write protection mask for development ECU */
		0x0000,			/* read protection mask for series ECU */
		0x0000,			/* write protection mask for series ECU */
		NULL			/* external function */
	}


};
#endif

__PRAGMA_USE__accpr__10ms__constant__s32__END
