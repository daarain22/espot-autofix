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
 *              DSM - fault event storage (DFES) - handles intermediate freeze frame data
 *
 * \scope       INT
 ***************************************************************************************************
 */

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
 * This function is called if an intermediate freeze frame snapshot
 * is requested for a specific DFC.
 *
 *
 * \param            Name of check
 * \return           void
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_CreatSusFrzFrm(DSM_DFCType CName)
{
    uint   numClass;
    uint16 numDfc;
    bool   allwNewEntry;

    numDfc = CName.id;
    numClass = DFES_GetFltCls(numDfc);
    allwNewEntry = (bool)((DFES_stDTCStorage & getDTCGroupMskOfEvent(numDfc))  == 0u);

    /* MISRA RULE 33 VIOLATION: split if case into three parts */
    if(    (numClass > 0)   /* fault class is not 0                 */
        && (!(SrvB_GetBit(((uint32)DFC_GetCtlDisableMsk(numDfc))
                    ,DFC_DISBL_MSK_DFC_UNUSED_POS)))  /* DFC is not static disabled           */
        && (   (DFC_GetCtlMSSelect(numDfc) == 0)      /* DFC independent from ECU Id or       */
            || (DFC_GetCtlMSECUId(numDfc) == DFC_GetECUId()) )     /* current ECU Id selected */
            )
    {
        uint8 idxSuggEntry;
        uint8 idxDfesLck; // valid entry under lock
        uint8 newEntryPrio = 0x00; // init value, real usage restricted by allwNewEntry

        /* search for entry before lock */
        idxSuggEntry = DFES_GetOrdEntry(numDfc);

        if (allwNewEntry)
        {
            /* the state priority of suspected freezeframe is SERVICE,
             * so it must beat other entries in state SERVICE via higher class priority */
            newEntryPrio = DFES_GetPrioDfcEntrySt(numDfc, DFES_ENTRYST_FRZONLY);
        }

        DSM_LCK_START();

        /* validate suggested entry */
        idxDfesLck = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);

        if(  (allwNewEntry)
           &&(idxDfesLck == IDX_NOT_VALID)
        )
        {
            /* try to create a new entry */
            idxDfesLck = DFES_CreatOrdEntry(numDfc, newEntryPrio);
        }

        if (idxDfesLck != IDX_NOT_VALID)
        {
            /* a new entry has already the init request from DFES_CreatOrdEntry */
            DFES_UpdDataSt(idxDfesLck, DFES_RPRT_CRTSUSFRZ);
        }

        DSM_LCK_END();
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * This function is called if an intermediate freeze frame snapshot should be discarded
 * for a specific DFC.
 *
 *
 * \param            Name of check
 * \return           void
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_DltSusFrzFrm(DSM_DFCType CName)
{

    uint16 numDfc;
    uint8 idxSuggEntry;
    uint8 idxDfesLck; // valid entry under lock

    numDfc = CName.id;

    /* search for entry before lock */
    idxSuggEntry = DFES_GetOrdEntry(numDfc);

    DSM_LCK_START();

    /* validate suggested entry */
    idxDfesLck = DFES_GetOrdValidEntry(numDfc, idxSuggEntry);

    if (idxDfesLck != IDX_NOT_VALID)
    {
        DFES_UpdDataSt(idxDfesLck, DFES_RPRT_DLTSUSFRZ);
    }

    DSM_LCK_END();
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * This function is called to check whether freeze frame values are available for a specific DFC.
 * The result is based on the decoupled dfes entry state.
 *
 * \param            Name of check
 * \return           DFES_ST_SUSFRZFRM_EMPTY            = 1 if no entry for this DFC is existing
 * \return           DFES_ST_SUSFRZFRM_ALLOC_FRZ_ONLY   = 2 in case freeze frame value
                                                            is available
 * \return           DFES_ST_SUSFRZFRM_ALLOC_CHANGEABLE = 4 if entry is linked to a DFC but
                                                            can be overwritten
 * \return           DFES_ST_SUSFRZFRM_FAULT_LINKED     = 8 if freeze frame value is
                                                            promoted to a fault
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_GetSusFrzFrmSt(DSM_DFCType CName)
{
    uint   idxFES;     /* index of FES entry = direct reference                                   */
    uint   numChecknum;/* numeric id of DFC (not .id)                                             */
    uint   stEntry;    /* buffer for entry status                                                 */
    uint   retVal;     /* internal return value                                                   */

    numChecknum = CName.id;

    /* set return value to default (entry is used and linked to a fault) */
    retVal = DFES_ST_SUSFRZFRM_FAULT_LINKED;

    idxFES = DFES_ConvChkNum2Idx(numChecknum);
    if(idxFES != IDX_NOT_VALID)
    {
        /* get old status of entry  */
        stEntry = (uint) SrvB_GetBitField(DFES_stEntry[idxFES]
                                    ,DFES_ST_ENTRY_POS
                                    ,DFES_ST_ENTRY_LEN);

        if(stEntry == DFES_ST_ENTRY_PRIV_ALLOC_FRZ)
        {
            /* yes entry existing, and only freeze frame values are stored */
            retVal = DFES_ST_SUSFRZFRM_ALLOC_FRZ_ONLY;
        }

        if( (stEntry < DFES_ST_ENTRY_LEG_PEN))
        {
            /* yes entry existing, but can be overwritten/changed */
            retVal = DFES_ST_SUSFRZFRM_ALLOC_CHANGEABLE;
        }
    }
    else
    {
        /* no entry existing for this DFC  */
        retVal = DFES_ST_SUSFRZFRM_EMPTY;
    }
    return(retVal);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
