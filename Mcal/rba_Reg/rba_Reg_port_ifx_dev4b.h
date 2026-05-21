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

#ifndef RBA_PORT_IFX_DEV4B_H
#define RBA_PORT_IFX_DEV4B_H

#include "rba_Reg_attrb.h"

/*ul suffix in C context */

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for all parallel ports on ifx_dev4b
 *
 * \scope           INTERN
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 OUT;
    volatile uint32 OMR;
    volatile uint32 ID;
    volatile uint32 RESERVED0[1];
    volatile uint32 IOCR0;
    volatile uint32 IOCR4;
    volatile uint32 IOCR8;
    volatile uint32 IOCR12;
    volatile uint32 RESERVED1[1];
    volatile uint32 IN;
    volatile uint32 RESERVED2[6];
    volatile uint32 PDR0;
    volatile uint32 PDR1;
    volatile uint32 RESERVED3[2];
    volatile uint32 ESR;
    volatile uint32 RESERVED4[3];
    volatile uint32 PDISC;
    volatile uint32 PCSR;
    volatile uint32 RESERVED5[2];
    volatile uint32 OMSR0;
    volatile uint32 OMSR4;
    volatile uint32 OMSR8;
    volatile uint32 OMSR12;
    volatile uint32 OMCR0;
    volatile uint32 OMCR4;
    volatile uint32 OMCR8;
    volatile uint32 OMCR12;
    volatile uint32 OMSR;
    volatile uint32 OMCR;
    volatile uint32 RESERVED6[24];
    volatile uint32 ACCEN1;
    volatile uint32 ACCEN0;
} rba_Reg_PortsUniv_tst;

#include "rba_Reg_p00_ifx_dev4.h"
#include "rba_Reg_p01_ifx_dev4.h"
#include "rba_Reg_p02_ifx_dev4.h"
#include "rba_Reg_p10_ifx_dev4.h"
#include "rba_Reg_p11_ifx_dev4.h"
#include "rba_Reg_p12_ifx_dev4.h"
#include "rba_Reg_p13_ifx_dev4.h"
#include "rba_Reg_p14_ifx_dev4.h"
#include "rba_Reg_p15_ifx_dev4.h"
#include "rba_Reg_p20_ifx_dev4.h"
#include "rba_Reg_p21_ifx_dev4.h"
#include "rba_Reg_p22_ifx_dev4.h"
#include "rba_Reg_p23_ifx_dev4.h"
#include "rba_Reg_p24_ifx_dev4.h"
#include "rba_Reg_p25_ifx_dev4.h"
#include "rba_Reg_p26_ifx_dev4.h"
#include "rba_Reg_p30_ifx_dev4.h"
#include "rba_Reg_p31_ifx_dev4.h"
#include "rba_Reg_p32_ifx_dev4.h"
#include "rba_Reg_p33_ifx_dev4.h"
#include "rba_Reg_p34_ifx_dev4.h"
#include "rba_Reg_p40_ifx_dev4.h"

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
