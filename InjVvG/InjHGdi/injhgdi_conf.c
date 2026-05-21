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

#include "injhgdi_prot.h"
#include "injhgdi_conf.h"
#include "rba_Gtm.h"

#define INJHGDI_MINOFFTIME_400NS    RBA_GTM_TBUTS0_US_2_TICKS(INJHGDI_MINOFFTIME)
#define INJHGDI_TBOOST_400NS        RBA_GTM_TBUTS0_US_2_TICKS(INJHGDI_TBOOST_GDI)

const InjHGdi_Const_t InjHGdi_Const =
{
    {
        /* numMaxInj */
        INJHGDI_NUMMAXINJ,
        /* buffer size for captured data */
        INJHGDI_NUMMAXCAPINJ,
        /* numChl */
        INJHGDI_NUMCHL,
        /* basis index of ATOM IDs (i.e. index of chl0) */
        rba_Gtm_Atom_InjHGdi_Chl00,
        /* basis index of MCS IDs (i.e. index of chl0) */
        rba_Gtm_Mcs_InjHGdi_Chl00,
        /* tBoost */
        INJHGDI_TBOOST_400NS,
        /* InjMinOffTime */
        INJHGDI_MINOFFTIME_400NS
    },
    {
        {/* channel 0 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH0_INJTYP,
        },
        {/* channel 1 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH1_INJTYP,
        },
        {/* channel 2 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH2_INJTYP,
        },
#if(INJHGDI_NUMCHL > 3)
        {/* channel 3 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH3_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 4)
        {/* channel 4 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH4_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 5)
        {/* channel 5 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH5_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 6)
        {/* channel 6 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH6_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 7)
        {/* channel 7 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH7_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 8)
        {/* channel 8 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH8_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 9)
        {/* channel 9 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH9_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 10)
        {/* channel 10 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH10_INJTYP,
        },
#endif
#if(INJHGDI_NUMCHL > 11)
        {/* channel 11 */
            /* Injection scheme (GDI or PFI) */
            INJHGDI_CH11_INJTYP,
        },
#endif
    }
};
