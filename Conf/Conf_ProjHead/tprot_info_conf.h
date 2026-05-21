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
#ifndef _TPROT_INFO_CONF_H
#define _TPROT_INFO_CONF_H

/**
 *********************************************************************
 * \moduledescription
 *          Interface header file for INFO blocks
 *
 * \scope           [API]
 *********************************************************************
 */

/*
 *********************************************************************
 * Includes
 *********************************************************************
 */

/* !!! Any changes here must be applied also to tprot_info_conf.c !!! */
/* Infos in internal info table of TPROT */
typedef enum
{
    TPROT_VERSION_INFO_E,
    TPROT_TP_PROG_INI_E,
    TPROT_TP_INI_E,
    TPROT_AUTH_F1_E,
    TPROT_AUTH_F2_E,
    TPROT_AUTH_F3_E,
    TPROT_AUTH_F4_E,
    TPROT_AUTH_F5_E,
    TPROT_ECUMODE_GETMODE_E,
    TPROT_RTTP_F1_E,
    TPROT_RTTP_F2_E,
    TPROT_RTTP_F3_E,
    TPROT_TEST1_E,
    TPROT_TEST2_E,
    TPROT_FW_F1_E,
    TPROT_FW_F2_E,
    TPROT_FW_F3_E,
    TPROT_FW_F4_E,
    TPROT_FW_F5_E,
    TPROT_FW_F6_E,
    TPROT_FW_F7_E,
    TPROT_PASSWD_F1_E,
    TPROT_SIGN_F1_E,
    TPROT_SIGN_F2_E,
    TPROT_SIGN_F3_E,
    TPROT_HASH_F1_E,
    TPROT_HASH_F2_E,
    TPROT_HASH_F3_E,
    TPROT_RTTP_F4_E,
    TPROT_ECUMODE_F1_E,
    TPROT_ECUMODE_F2_E,
    TPROT_CIPHER_F1_E,
    TPROT_CIPHER_F2_E,
    TPROT_CIPHER_F3_E,
    TPROT_CFGSRV_F1_E,
    TPROT_ECUMODE_F3_E,
    TPROT_VERSION_WORD_E,
    TPROT_MAGIC_WORD_E,
    TPROT_PAV_PRJ1_WORD_E,
    TPROT_PAV_F1_E,
    TPROT_CEP_F1_E,
    TPROT_CEP_F2_E,
    TPROT_CEP_IDENT_E,
    TPROT_TP_CONF2_E,
    TPROT_PAV_PASSWD_WORD_E,
    TPROT_HASH_F4_E,
    TPROT_NUM_INT_INFO_E                /* Number of infos of internal table    */
}TPROT_IntInfo_t;

/* Infos in external info table of SB */
typedef enum
{
    TPROT_TP_CONF_E,
    TPROT_PAV_E,
    TPROT_VERSION_E,
    TPROT_NUM_EXT_INFO_E                   /* Number of infos of external table    */
}TPROT_ExtInfo_t;


#endif
