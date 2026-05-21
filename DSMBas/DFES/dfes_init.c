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
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Initialization of the DFES:
 *
 * Is called during initialization
 * Reset of RAM to 0 must be done from the boot code.
 * no protection of access is done at this time (no use of atomic)
 *
 * param             stInit: DCy complete or not complete
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources    no report of fault is allowed until this function is finished
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_Proc_Ini( void)
{
    uint8  idx;                 /* loop variable                                                 */

    /* do initialization of DFES
     * - after executing potential orders from previous cycle
     *   (potential orders are improbable and consistency of data during storing is unclear
     *    - but complete order handling under all conditions)
     * - restore potential PDTCs from EEP
     * - execute cycle transition
     *   (must be executed after PDTC restoring to allow healing of PDTCs!)
     *
     * In order to use the same code as for ReInit the regular scan-order function is called.
     * The transition request per entry is inserted via ScanOrder parameter and ScanOrder is called.
     *
     * set/use global state for Operation~ or Driving Cycle initialization DSMAux_stDcy */

    /* Design considerations:
     * Any pending transition (reset during transition [Clear|Reinit] or API Clear)
     * is executed.
     * Advantage:
     *   all DFC reports are considered, no gap
     * Disadvantage:
     *   In case of ReInit two cycle transitions might be executed.
     *   [This can not be excluded :
     *      if the entry was scanned before the Reset transition cycle 1 is executed
     *      executing init (due to Reset) again will execute a 2nd cycle transition.
     *      This is inevitable, since the "transition marked" entry must execute a transition
     *      and the internal transition progress / scan order progress is not stored...]    */

    /* complete last cycle, pending transitions */
    for(idx = 0; idx < (uint) DFES_numEntries  ; idx++)
    {
        /* execute complete scan
         * to handle (at least) all previous stored transitional requests
         * */
        DFES_ScanOrder(idx, 0u, 0u);
    }

    /* Read EEP block - and publish global states;
     * [DFES_PdtcRead() reads EEP block - with optional PDTC states..]
     * calling with valid protected RAM will change no state at all ...
     *
     * The stored PDTC entries are inserted/restored via order interface
     * (unless entries already exist)
     */
    DFES_PdtcRead();

    /* execute cycle transition */
    for(idx = 0; idx < (uint) DFES_numEntries  ; idx++)
    {
        /* enforce cycle transition */
        DFES_ScanOrder(idx, 0u, 1u);
    }

    /* here from DFES point of view the old cycle is finished - all open events are booked.
     * [necessary, but not complete condition for new cycle -
     *   DSMAux responsible for coordination of different DSM FCs]
     *
     * initialize outstate based on [potentially new] entry state and fault class calibration
     */
    DFES_IniOutState();

    /* initialize offset/start of DFC specific environment data             */
#if (DFES_NUM_COMMON_ENV_DID > 0)
    DFES_xAsgnEnvAllDataSize = (uint8)DFES_GetSvcEnvDatLenDid(&DFES_xAsgnEnvAllSetsDid_CA[0],
                                                        DFES_NUM_COMMON_ENV_DID - 1,
                                                        DFES_numSizeEnvRAM);
#elif (DFES_NUM_COMMON_ENV_SIGNALS > 0)
    DFES_xAsgnEnvAllDataSize = (uint8)DFES_GetSvcEnvDatLen( &DFES_xAsgnEnvAllSetsSig_CA[0],
                                                     DFES_NUM_COMMON_ENV_SIGNALS - 1,
                                                     DFES_numSizeEnvRAM);
#else
    DFES_xAsgnEnvAllDataSize = 0;
#endif
    /* in case of Reset during re-init transition:
     * prevent double execution of reInit
     * [in case of interrupted clear the whole clear is repeated] */
    DSMAUX_TeminateTranJob( DSM_TRAN_REINI);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * Re-initialization of the DFES:
 *
 * Is called after detection of canceled postdrive.
 *
 *
 *
 * param             void
 * \return           void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFES_ReInit(void)
{
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


