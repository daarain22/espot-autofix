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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

 /**
 ***************************************************************************************************
 * \moduledescription
 *     Inline function to read switch value either from EEPRAM or application value
 *
 * \scope
 ***************************************************************************************************
 */

#ifndef _SSWTS_GETSWT_INL_H
#define _SSWTS_GETSWT_INL_H

/**************************************************************************************************/
/* Function Name        : SSwtS_RdSwt()                                                           */
/* Function description : Inline function to read switch value                                    */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        NumId                Switch identifier to reference the switch          */
/*                        SwtVal               pointer to switch value read from EEPRAM or dataset*/
/*                                                                                                */
/* Return value         : stErr                Error status of the read operation                 */
/**************************************************************************************************/

inline bool SSwtS_RdSwt(SSwtS_Id_t NumId,SSwtS_Val_t *SwtVal) __attribute__ ((always_inline));
inline bool SSwtS_RdSwt(SSwtS_Id_t NumId,SSwtS_Val_t *SwtVal)
{

    uint8 stEep;                    /* Return value of Eep_ReadRam                                */
    bool stErr;                     /* Error status of EEP read operation                         */
    uint16 stBlk;                   /* SSwtSDat block initialisation status                       */
    uint16 OfsId;                   /* Offset of SID                                              */
    SSwtS_Val_t Val;                /* Value of the switch                                        */
    const uint8  * applStruct;      /* Pointer to the application data                            */
    uint16 BlkNum[3] = {SSWTS_BLK}; /* SSwtSDat EEP block number                                  */

    /* Initialise the dataset pointer */
    /* MISRA RULE 45 VIOLATION: It is necessary to access the calibration array centrally         */
    applStruct = (const uint8 *)(&SSwtS_Val);

    /* Check for configured switch */
    if(NumId < SSWTS_NUM_ID_E)
    {
        /* Switch to be read from EEPRAM */
        if(SSwtS_swtGlbTyp_C != SSWTS_TYPE_DATASET)
        {
            /* Read the SSwtSDat block initialisation status */
            stBlk = Eep_ReadBlockStatus(SSWTS_BLK);

            /* Value read from EEPRAM only if block initialisation status is ok */
            if((stBlk & EEP_STAT_INI_ORGVAL_MSK) != FALSE)
            {
                /* EEP initialisation is ok */
                stErr = FALSE;

                /* SID Offset Estimation */
                OfsId = BlkNum[1]+SSwtS_CfgTab_cs[NumId-1].byte;

                /* Read the byte containing the variant data from EEPRAM */
                stEep = Eep_ReadRam(BlkNum[0],
                                    OfsId,
                                    sizeof(SSwtS_Val_t), &Val);

                /* To avoid MISRA warning */
                PARAM_UNUSED(stEep);

                /* Retrieve the switch value from the byte */
                Val = SrvB_GetBitField(Val, SSwtS_CfgTab_cs[NumId-1].bit, SSwtS_CfgTab_cs[NumId-1].size);

                /* Update the result with the variant data */
                *SwtVal = Val;
            }
            /* Incorrect EEP initialisation */
            else
            {
                /* Error status set to TRUE */
                stErr = TRUE;

                /* Use the application value as a default value */
                *SwtVal = applStruct[NumId-1];
            }
        }
        /* Variant data is to be read from dataset */
        else
        {
            /* No EEP error */
            stErr = FALSE;

            /* Variant data is read from application value */
            *SwtVal = applStruct[NumId-1];
        }
    }
    /* Dummy SID, no data in EEP */
    else
    {
        /* No EEP error */
        stErr = FALSE;

        /* Variant data is read from application value */
        *SwtVal = applStruct[NumId-1];
    }

    return(stErr);
}


#endif
