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

#ifndef RBA_GTM_CFG_H
#define RBA_GTM_CFG_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#define RBA_GTM_REVISION 105



#define RBA_GTM_FORCINT STD_OFF



#define RBA_GTM_MSK_WR_RSP STD_OFF



#define RBA_GTM_ARU_RTT_FACTOR 113


/* CMU clock bus timing macros */

#define RBA_GTM_NUM_TIM_MODULES     6u
#define RBA_GTM_NUM_TIM_CHANS       8u
#define RBA_GTM_NUM_TOM_MODULES     5u
#define RBA_GTM_NUM_TOM_CHANS      16u
#define RBA_GTM_NUM_ATOM_MODULES    9u
#define RBA_GTM_NUM_ATOM_CHANS      8u
#define RBA_GTM_NUM_MCS_MODULES     6u
#define RBA_GTM_NUM_MCS_CHANS       8u
#define RBA_GTM_NUM_BRC_MODULES     1u
#define RBA_GTM_NUM_BRC_SRC        12u
#define RBA_GTM_NUM_BRC_DEST       22u
#define RBA_GTM_NUM_FIFO_MODULES    2u
#define RBA_GTM_NUM_FIFO_CHANS      8u
#define RBA_GTM_NUM_SPE_MODULES     4u
#define RBA_GTM_NUM_ECLK            3u


/* SYSCLK */
#define RBA_GTM_SYSCLK_F_HZ         100000000u // Hz SYSCLK frequency
#define RBA_GTM_SYSCLK_F_MHZ              100u // MHz SYSCLK frequency
/* GCLK */
#define RBA_GTM_GCLK_F_HZ            40000000u // Hz GCLK frequency
#define RBA_GTM_GCLK_F_MHZ                 40u // MHz GCLK frequency
/* CLK0 */
#define RBA_GTM_CLK0_T_NS                  25 // ns CLK0 cycle period duration
#define RBA_GTM_CLK0_F_HZ            40000000u // Hz CLK0 frequency
#define RBA_GTM_CLK0_DIV                    1u // divider value
/* CLK1 */
#define RBA_GTM_CLK1_T_NS                  50 // ns CLK1 cycle period duration
#define RBA_GTM_CLK1_F_HZ            20000000u // Hz CLK1 frequency
#define RBA_GTM_CLK1_DIV                    2u // divider value
/* CLK2 */
#define RBA_GTM_CLK2_T_NS                 400 // ns CLK2 cycle period duration
#define RBA_GTM_CLK2_F_HZ             2500000u // Hz CLK2 frequency
#define RBA_GTM_CLK2_DIV                   16u // divider value
/* CLK3 */
#define RBA_GTM_CLK3_T_NS                  25 // ns CLK3 cycle period duration
#define RBA_GTM_CLK3_F_HZ            40000000u // Hz CLK3 frequency
#define RBA_GTM_CLK3_DIV                    1u // divider value
/* CLK4 */
#define RBA_GTM_CLK4_T_NS             1638400 // ns CLK4 cycle period duration
#define RBA_GTM_CLK4_F_HZ         610.3515625u // Hz CLK4 frequency
#define RBA_GTM_CLK4_DIV                65536u // divider value
/* CLK5 */
#define RBA_GTM_CLK5_T_NS            26214400 // ns CLK5 cycle period duration
#define RBA_GTM_CLK5_F_HZ      38.14697265625u // Hz CLK5 frequency
#define RBA_GTM_CLK5_DIV              1048576u // divider value
/* CLK6 */
#define RBA_GTM_CLK6_T_NS               62500 // ns CLK6 cycle period duration
#define RBA_GTM_CLK6_F_HZ               16000u // Hz CLK6 frequency
#define RBA_GTM_CLK6_DIV                 2500u // divider value

#define RBA_GTM_CMU_CLK_EN      0x00802AAA
#define RBA_GTM_CMU_FXCLK_CTRL  0x00000001


#define RBA_GTM_TBU0_CLKSRC   1u
#define RBA_GTM_TBU0_T_NS     RBA_GTM_CLK1_T_NS
#define RBA_GTM_TBU0_F_HZ     RBA_GTM_CLK1_F_HZ
#define RBA_GTM_TBU0_DIV      RBA_GTM_CLK1_DIV
#define RBA_GTM_TBU0_MODE     1u
#define RBA_GTM_TBU1_CLKSRC   0u
#define RBA_GTM_TBU1_T_NS     RBA_GTM_CLK0_T_NS
#define RBA_GTM_TBU1_F_HZ     RBA_GTM_CLK0_F_HZ
#define RBA_GTM_TBU1_DIV      RBA_GTM_CLK0_DIV
#define RBA_GTM_TBU1_MODE     0u
#define RBA_GTM_TBU2_CLKSRC   0u
#define RBA_GTM_TBU2_T_NS     RBA_GTM_CLK0_T_NS
#define RBA_GTM_TBU2_F_HZ     RBA_GTM_CLK0_F_HZ
#define RBA_GTM_TBU2_DIV      RBA_GTM_CLK0_DIV
#define RBA_GTM_TBU2_MODE     0u
#define RBA_GTM_TBU_CHEN      0x00000002



/* RBA_GTM_CFG_H */
#endif
