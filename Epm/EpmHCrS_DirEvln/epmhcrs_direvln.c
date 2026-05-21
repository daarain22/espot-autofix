/*<RBHead>
 ***************************************************************************************************
 *                                                                                                 *
 *                      ROBERT BOSCH GMBH                                                          *
 *                          STUTTGART                                                              *
 *                                                                                                 *
 *          Alle Rechte vorbehalten - All rights reserved                                          *
 *                                                                                                 *
 ***************************************************************************************************
 </RBHead>*/

 /* Include Headerfiles                                                                           */
 /* ===================                                                                           */

#include "common.h"
#include "epmhcrs_direvln_inf.h"

/*
 ***************************************************************************************************
 * Check of system constants
 ***************************************************************************************************
 */

#ifndef EPM_DGIDYNCHG_SC
    #error >>>> 'EPM_DGIDYNCHG_SC' not defined!
#endif
#ifndef EPM_DGIPLSRNG_SC
    #error >>>> 'EPM_DGIPLSRNG_SC' not defined!
#endif
#ifndef EPM_DGIDIRFRCD_SC
    #error >>>> 'EPM_DGIDIRFRCD_SC' not defined!
#endif
#ifndef EPM_DGIDIRCORRN_SC
    #error >>>> 'EPM_DGIDIRCORRN_SC' not defined!
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (EPMHCRS_DGIDIREVLN)

// Plausibilisation error counters
        EpmHCrS_DirEvlnErrCnt_t  EpmHCrS_DirEvlnErrCnt;
// CrS positions for counting plausibilisation errors
        uint8                    EpmHCrS_stErrCntMsk [EPMHCRS_NUMDIREVLNERR];
// Conditions correlated to set of plausibility error counters
static  uint8                    EpmHCrS_stDirEvlnMsk[EPMHCRS_NUMDIREVLNERR];

#endif

EpmHCrS_TiDGIPlsLim_t    EpmHCrS_TiDGIPlsLim;         // DGI pulse duration parameters


#if (EPM_DGIDIRFRCD_SC)

/*
****************************************************************************************************
* EpmHCrS_DirFrcd_Proc_10ms
*
* This process detects an active starter as definite constraint for forward rotation of engine.
* This process has to be scheduled at 10ms-raster after process Strt_VDModel_Proc_10ms
*
* \send       EpmHCrS_stDirFrcd :  forward rotation direction forced
****************************************************************************************************
*/

void EpmHCrS_DirFrcd_Proc_10ms(void)
{
    if (
    #if (PTACTVN_SC==0)
    ( Strt_stStaActv > 0 ) /* engine is being started: */
	#elif (PTACTVN_SC==1)
    ((Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
    #endif
	&& (DSM_GetDscPermission(FId_EpmHCrSDirFrcd)) &&
       ((EpmHCrS_stDirFrcdMsk_C & EPMHCRS_DIRFRCDSTRT) != 0) &&
        (Epm_nEngInc10ms > EpmHCrS_nEngFrcdStrt_C))

    {
        // set bit according to rotation forced by starter
        EpmHCrS_stDirFrcd  |= EPMHCRS_DIRFRCDSTRT;
    }
    else
    {
        // reset bit according to rotation forced by starter
        EpmHCrS_stDirFrcd  &= ~EPMHCRS_DIRFRCDSTRT;
    }
}

#endif


/*
**************************************************************************************************
* EpmHCrS_RstDirEvln
*
* This function resets activation of plausibilisation in initialisation or timeout
* \param           none
* \return          none
**************************************************************************************************
*/

void EpmHCrS_RstDirEvln(void)
{
    if ( Epm_SensTypCrS == DGI)
    {
        #if ((EPMHCRS_DGIDIRCORRN) || (EPM_DGIDYNCHG_SC))
        EpmHCrS_swtDirCorr = FALSE;
        #endif
        EpmHCrS_swtEnaDirPlaus = FALSE;
    }
}


/*
**************************************************************************************************
* EpmHCrS_DirEvlnInin
*
* This function resets direction evaluation in initialisation
* \param           none
* \return          none
**************************************************************************************************
*/

void EpmHCrS_DirEvlnInin(void)
{
    #if (EPMHCRS_DGIDIREVLN)
    if ( Epm_SensTypCrS == DGI)
    {
        #if (EPM_DGIPLSRNG_SC)
        EpmHCrS_stDirEvlnMsk [EPMHCRS_PLSRNG] = EPMHCRS_PLSRNG_MSK;
        #endif
        #if (EPM_DGIDYNCHG_SC)
        EpmHCrS_stDirEvlnMsk [EPMHCRS_DIRDYN] = EPMHCRS_DIRDYN_MSK;
        EpmHCrS_stDirEvlnMsk [EPMHCRS_DIRCHG] = EPMHCRS_DIRCHG_MSK;
        EpmHCrS_stErrCntMsk  [EPMHCRS_DIRDYN] = EpmHCrS_stErrCntMskDirDyn_C;
        EpmHCrS_stErrCntMsk  [EPMHCRS_DIRCHG] = EpmHCrS_stErrCntMskDirChg_C;
        #endif
        #if (EPM_DGIDIRFRCD_SC)
        EpmHCrS_stDirEvlnMsk [EPMHCRS_DIRFRC] = EPMHCRS_DIRFRC_MSK;
        EpmHCrS_stErrCntMsk  [EPMHCRS_DIRFRC] = EpmHCrS_stErrCntMskDirFrcd_C;
        #endif
        #if (EPMHCRS_DGIDIRCORRN)
        {
            EpmHCrS_stPlsIgnMsk = EpmHCrS_stPlsIgnDefMsk_C;
            EpmHCrS_stDirChgMsk = EpmHCrS_stDirChgDefMsk_C;
        }
        #endif
    }
    #endif
    EpmHCrS_stDirEvln   = EPMHCRS_PLAUS_OK;
    EpmHCrS_RstDirEvln();
}





#if (EPMHCRS_DGIDIRCORRN)

/*
**************************************************************************************************
* EpmHCrS_SetDirSubFct
*
* This function sets the masks for adaptation of rotation information (ignoring pulse or
* changing rotation direction) dependend on reason of plausibility error (bit position in mask
* according to evaluation state EpmHCrS_stDirEvln).
*
* \param        idxDFC            : index of referenced plausibility error
* \return       none
**************************************************************************************************
*/

void EpmHCrS_SetDirSubFct(uint8 idxErr)
{
    uint8 stMsk = EpmHCrS_stDirEvlnMsk[idxErr];
    EpmHCrS_stPlsIgnMsk |= (EpmHCrS_stPlsIgnMsk_C & stMsk);
    EpmHCrS_stDirChgMsk |= (EpmHCrS_stDirChgMsk_C & stMsk);
}

/*
**************************************************************************************************
* EpmHCrS_RstDirSubFct
*
* This function resets the masks for adaptation of rotation information (ignoring pulse or
* changing rotation direction) to default values from initialisation. The adaptation of rotation
* information of plausibility errors calibrated in default masks will take effekt immediately
* independent on debouncing state of correlated DFC.
*
*
* \param        idxDFC            : index of referenced plausibility error
* \return       none
**************************************************************************************************
*/


void EpmHCrS_RstDirSubFct(uint8 idxErr)
{
    uint8 stMsk = EpmHCrS_stDirEvlnMsk[idxErr];
    EpmHCrS_stPlsIgnMsk = ((EpmHCrS_stPlsIgnMsk & ~stMsk) | (EpmHCrS_stPlsIgnDefMsk_C & stMsk));
    EpmHCrS_stDirChgMsk = ((EpmHCrS_stDirChgMsk & ~stMsk) | (EpmHCrS_stDirChgDefMsk_C & stMsk));
}

#endif



/*
****************************************************************************************************
* EpmHCrS_SetEngStop:    This function set the rotation direction state to stopped
*
*
* \param                none
* \return               none
****************************************************************************************************
*/

void EpmHCrS_SetEngStop(void)
{
    // set engine rotation state to stopped
    EpmHCrS_stRotDir    = EPMHCRS_ROT_STOP;
    EpmHCrS_stRotDirRaw = EPMHCRS_ROT_STOP;
    if (Epm_SensTypCrS == DGI)
    {
        EpmHCrS_stDirEvln   = EPMHCRS_PLAUS_OK;
    }
}
