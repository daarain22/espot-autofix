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
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "common.h"
#include "epm_ini_inf.h"

/*
 ***************************************************************************************************
 * check all defines and (system-)constants for validity and implementation
 ***************************************************************************************************
 */

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef EPM_TDCDSTCLB_SC
    #error >>>> 'EPM_TDCDSTCLB_SC' not defined!
#endif

#ifndef TDC_UNEQLGEOM_SY
    #error >>>> 'TDC_UNEQLGEOM_SY' not defined!
#endif

#ifndef NUMCYLCAL_SY
    #error >>>> 'NUMCYLCAL_SY' not defined!
#endif

#ifndef NUMCYLACT_SY
    #error >>>> 'NUMCYLACT_SY' not defined!
#endif


/*
 **************************************************************************************************
 * Defines
 **************************************************************************************************
 */

/*
 **************************************************************************************************
 * Type definition
 **************************************************************************************************
 */


/*
 **************************************************************************************************
 * Variables
 **************************************************************************************************
 */

// define internal variable for use in services
uint8 Epm_numCylInt;



/*
 **************************************************************************************************
 * used functions
 **************************************************************************************************
 */

/**
 **************************************************************************************************
 *
 * ECU Ini of Epm System
 *
 * Typ: INI PROCESS
 *
 * Initialize all relevant data for Epm during ECU start up.
 * This function initializes the variables declared inside STC EPM
 *
 **************************************************************************************************
 */
void Epm_Proc_Ini(void)
{
    sint32 ctTdc;
    sint16 phiDiffTdc;

    //------------------------------------------------------------------------
    // Initialize variables only of epm component
    //------------------------------------------------------------------------
#if (NUMCYLCAL_SY == 0)
    Epm_numCyl      = NUMCYLACT_SY;         // message gets fixed number
#else
    Epm_numCyl      = Epm_numCyl_C;         // Init number of cylinder
#endif

    Epm_numCylInt   = Epm_numCyl;           // needed because message mustn't be used in services

    /* initialize array of cylinder positions */
    phiDiffTdc = SrvB_Div16( (SrvB_MulDiv32 (EPM_PHIMAX, 10, (sint32) Epm_numCyl) + 5 ), 10);
    Epm_phiDiffTDC = phiDiffTdc;     // send distance of two TDCs as message

#if ( (EPM_TDCDSTCLB_SC == 1) && (CMBTYP_SY == CMBTYP_GS) )
    /* helper synchro for DS not available, cause no ESC package not adapted at the moment */
    /* all TDCs are extracted from array Epm_phiTdc_CA */
#else
    // the position of the first TDC is given in all variants in Epm_phiTdc1_C
    Epm_phiCyl[0] = Epm_phiTdc1_C;
#endif




#if (EPM_TDCDSTCLB_SC == 1)

    #if (CMBTYP_SY == CMBTYP_DS)
        #error >>>> 'EPM_TDCDSTCLB_SC' == 1  not allowed for CMBTYP_DS, cause no ESC package available!
    #endif

        /* all TDCs are extracted from array Epm_phiTdc_CA */
        for (ctTdc = 0; ctTdc < Epm_numCyl ; ctTdc++)
        {
            Epm_phiCyl[ctTdc] = Epm_phiTdc_CA[ctTdc] & (sint16) EPM_PHIMAXMSK;
        }

#else
    #if (TDC_UNEQLGEOM_SY == 0)
        for (ctTdc = 1; ctTdc < Epm_numCyl ; ctTdc++)
        {
            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
            Epm_phiCyl[ctTdc] = (Epm_phiCyl[ctTdc - 1L] + phiDiffTdc) & (sint16) EPM_PHIMAXMSK;
        }
    #else
        Epm_phiCyl[1] = Epm_phiCyl[0] + Epm_phiTdcDst_C;
        for (ctTdc = 2; ctTdc < Epm_numCyl ; ctTdc++)
        {
            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
            Epm_phiCyl[ctTdc] = (Epm_phiCyl[ctTdc-2] + (phiDiffTdc * 2)) & (sint16) EPM_PHIMAXMSK;
        }
    #endif /* (TDC_UNEQLGEOM_SY == 0)*/

#endif /*  (EPM_TDCDSTCLB_SC == 1 (ARRAY)) */

#if (PTACTVN_SC == 1)
    Epm_stStrtActvTyp = Epm_stStrtActvTyp_C;
#endif
}

/**
 **************************************************************************************************
 *
 * ECU Ini of Epm System
 *
 * Typ: INI PROCESS
 *
 * This function starts the EPM-system after all EPM-STCs are initializes. No EPM-ini-Process must
 * be after this function!
 *
 **************************************************************************************************
 */
void Epm_Last_Proc_IniEnd(void)
{
    /* Enable the EPM Events */
    EpmHInt_Init();

    /* must be the last function call */
    EpmHCrS_StrtSigMode();

}
