/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:$
* $Namespace_:$
* $Class_____:$
* $Name______:$
* $Variant___:$
* $Revision__:$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DIAGADAPTAPPL_PUB_H
#define _DIAGADAPTAPPL_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *      Public header for diagadaptappl module : Diagnostic Adapter Appl
 *
 * \scope              [API]
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */

/* ADAPTER : Relevant contents from diagcomappl_pub.h file */
/**
 ***************************************************************************************************
 * \moduldescription
 *          Header for KWP2000 session layer and service distributor
 *
 * \scope   CONF
 ***************************************************************************************************
 */

/*
 **************************************************************************************************
 *    Defines
 **************************************************************************************************
 */



/*
 **************************************************************************************************
 *    Type definitions
 **************************************************************************************************
 */

/**************************************************************************************************/
/*                                                                                                */
/* DEFINITION OF DIAGNOSTIC MODES:                                                                */
/* ===============================                                                                */
/*                                                                                                */
/* Instructions:                                                                                  */
/*                                                                                                */
/*   #define DIAGCOM_DIAMODES          \                                                            */
/*   DGM(name_of_diagnostic_mode_1) \                                                            */
/*   DGM(name_of_diagnostic_mode_2) \                                                            */
/*   ...                            \                                                            */
/*   DGM(name_of_diagnostic_mode_n)                                                              */
/*                                                                                                */
/* name_of_diagnostic_mode_x: use capital letters (max. 19 characters)                            */
/* maximum 32 diagnostic modes                                                                    */
/* Don't use a name which is already used for status information (STAT()).                        */
/*                                                                                                */
/*                                                                                                */
/* Use macro DGM(name_of_diagnostic_mode_x) or                                                    */
/*           DIAGCOM_BP_name_of_diagnostic_mode_x_E to get bitposition of diagnostic mode.           */
/* Use macro DGM_BM(name_of_diagnostic_mode_x) or                                                 */
/*           DIAGCOM_name_of_diagnostic_mode_x_DB32 to get bitmask of diagnostic mode.             */
/*                                                                                                */
/**************************************************************************************************/

/* Position of bit must correspond to position of diagnostic mode in table of diamodes */
/* --> configuration file for stds                                                   */

#define DIAGCOM_DIAMODES                                                                           \
DGM(DEFAULT)                                     /* Default mode (active after start of com.)  */  \
DGM(PROGRAMMING)                                 /* ECU programming mode (customer programming)*/  \
DGM(EXTENDED)                                    /* Extended mode */




#endif    /* _DIAGADAPTAPPL_PUB_H */
