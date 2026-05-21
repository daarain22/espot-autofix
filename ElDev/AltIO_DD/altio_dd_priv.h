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
 
 

/**
 ***************************************************************************************************
 * \moduledescription
 *                      Private header for the DD for Alternator DE.
 *
 * \scope               [INTERN]
 ***************************************************************************************************
 */

#ifndef _ALTIO_DD_PRIV_H
#define _ALTIO_DD_PRIV_H

/* # defines for the alternator state */

/* bitfield positions and bitfield lenghts of values in registers from bss interface              */
#define ALTIO_BP_UALT           0       /* bp of alternator voltage value in register 0           */
#define ALTIO_BL_UALT           6       /* bl of alternator voltage value in register 0           */
#define ALTIO_BP_TLR            6       /* bp of load response time in register 0                 */
#define ALTIO_BL_TLR            2       /* bl of load response time in register 0                 */
#define ALTIO_BP_DFM            0       /* bp of DF-monitor value in register 2                   */
#define ALTIO_BL_DFM            5       /* bl of DF-monitor value in register 2                   */
#define ALTIO_BP_EF             5       /* bp of electrical error flag in register 2              */
#define ALTIO_BP_MF             6       /* bp of mechanical error flag in register 2              */
#define ALTIO_BP_HT             7       /* bp of high temperature error flag in register 2        */
#define ALTIO_BP_TYP            0       /* bp of alternator type in register 6                    */
#define ALTIO_BL_TYP            5       /* bl of alternator type in register 6                    */
#define ALTIO_BP_MANU           5       /* bp of alternator manufacturer in register 6            */
#define ALTIO_BL_MANU           3       /* bl of alternator manufacturer in register 6            */

/* registers in alternator with bss interface */
#define ALTIO_REGISTER_0        0       /* register 0: alternator voltage, load response time     */
#define ALTIO_REGISTER_2        2       /* register 2: DF-signal, el-error, mech-error, ht-error  */
#define ALTIO_REGISTER_6        6       /* register 6: type and manufacturer of alternator        */

/* conversion factors */
#define ALTIO_CONV_TIME_S       300     /* factor to convert the bss lr signal to Time_s (intern.)*/
#define ALTIO_CONV_PRC          31      /* factor to convert the bss df signal to Prc (internal)  */
#define ALTIO_CONV_VOLTBATT     20000   /* factor to convert mV/inc to Volt_Batt                  */
#define ALTIO_CONV_VOLTOFFS     200     /* factor to convert int -> 100mV/inc                     */
#define ALTIO_CONV_LRTIME       3000    /* factor to convert int -> 3s/inc                        */

/* alternator status values */
#define ALTIO_ALTCTLOFF         0       /* alternator voltage controller is off                   */
#define ALTIO_ALTCTLON          1       /* alternator voltage controller is on                    */


/* states of the alternator component driver */
#define ALTIO_ST_RESET          0       /* wait until reset is complete                           */
#define ALTIO_ST_INI            1       /* initial state                                          */
#define ALTIO_ST_WAIT           2       /* wait for bss interface to get ready                    */
#define ALTIO_ST_READ_WRITE_REG0     3       /* read/write alternator registers                   */
#define ALTIO_ST_READ_WRITE_REG2     4       /* read/write alternator registers                   */
#define BSS_ALT_ADDR 0x6
#define ALTIO_UALT_INI 0

/* further defines */
#define ALTIO_UALTBASE          10600   /* alternator voltage, base value [mV]                    */

#endif
