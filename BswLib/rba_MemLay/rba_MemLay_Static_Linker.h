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

#ifndef RBA_MEMLAY_STATIC_LCFG_H_
#define RBA_MEMLAY_STATIC_LCFG_H_

#if(MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  define CODE_SECTION text_vle
#  define FLAGS_CODE      FLAGS(axvl)
#else
#  define CODE_SECTION text
#  define FLAGS_CODE      FLAGS(axl)
#endif

/* MISRA RULE 19.10  VIOLATION: linker comandos (syntax is correct) */
#define RBA_MEMLAY_ALL_SUBSECTIONS(SECTION) \
    *(SECTION.a8)   \
    *(SECTION.a8..*)\
    *(SECTION.a8.*) \
    *(SECTION.a4)   \
    *(SECTION.a4..*)\
    *(SECTION.a4.*) \
    *(SECTION.a2)   \
    *(SECTION.a2..*)\
    *(SECTION.a2.*) \
    *(SECTION.a1)   \
    *(SECTION.a1..*)\
    *(SECTION.a1.*) \
    *(SECTION.ax)   \
    *(SECTION.ax..*)\
    *(SECTION.ax.*) \
    *(SECTION)      \
    *(SECTION..*)



/* RBA_MEMLAY_STATIC_LCFG_H_ */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

