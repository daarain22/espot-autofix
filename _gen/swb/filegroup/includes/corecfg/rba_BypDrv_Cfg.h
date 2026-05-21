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
</RBHead>*/

#ifndef RBA_BYPDRV_CFG_H
#define RBA_BYPDRV_CFG_H

/*
***************************************************************************************************
* BYPASS intervention points
***************************************************************************************************
*/

/* Expand CodeGenerated-Intervention-Points: */
#define rba_Byp_CodeGen(IpName, InputValue) (rba_Byp_CodeGen_##IpName(InputValue))

#define RBA_BYPDRV_NUMHOOKS    0uL
#define RBA_BYPDRV_NUMEHOOKS 0uL



#define ACCI_CALCREQ_END_BYP 

#define ACCI_FRCROAD_END_BYP 

#define ACCI_GOV_END_BYP 

#define ACCI_SPLTTRQ_END_BYP 

#define ACCI_STATE_END_BYP 

#define ACCPED_DRVDEMDES_END_BYP 

#define APP_VD_END_BYP 

#define COETS_STTRQLIMCALC_CALC_BYP 

#define COME_DEMCOORD_CALC_BYP 

#define COME_NMIN_END_BYP 

#define COME_TRQDESCOMP_END_BYP 

#define COME_TRQRESV_END_BYP 

#define COVMD_TRQCALC_END_BYP 

#define COVMD_TRQDESCOORD_CALC_BYP 

#define COVMD_TRQDESCOORD_END_BYP 

#define CRC_END_BYP 

#define ENG10MS_RTRQDRVDEM_BYP 

#define ENG10MS_RTRQFRC_BYP 

#define ENG10MS_TRQGBXCURR_BYP 

#define ENG10MS_TRQGBXDES_BYP 

#define ENG10MS_TRQINRENGNOEXTDEM_BYP 

#define ENG10MS_TRQINRENG_BYP 

#define PTODI_TRQCOMP_END_BYP 

#define PTODI_TRQDESCOORD_END_BYP 

#define SCTPMP2_END_BYP 

#define SCTPMP2_RPS_BYP 

#define STRG_TRQDES_END_BYP 

#define STRG_TRQRESV_END_BYP 

#define VMD_VIRTAPP_END_BYP 


/* RBA_BYPDRV_CFG_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
