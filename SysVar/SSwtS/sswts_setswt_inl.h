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
 *     Inline function to write switch value into EEPRAM
 *
 * \scope
 ***************************************************************************************************
 */

#ifndef _SSWTS_SETSWT_INL_H
#define _SSWTS_SETSWT_INL_H

/**************************************************************************************************/
/* Function Name        : SSwtS_WrSwt()                                                           */
/* Function description : Inline function to write switch value                                   */
/*                                                                                                */
/* Input parameters     : Name                 Description                                        */
/*                        NumId                Switch identifier to reference the switch          */
/*                        SwtVal               pointer to switch value to be written into EEPRAM  */
/*                                                                                                */
/* Return value         : stErr                Error status of the write operation                */
/**************************************************************************************************/

inline bool SSwtS_WrSwt(SSwtS_Id_t NumId, const SSwtS_Val_t *SwtVal) __attribute__ ((always_inline));
inline bool SSwtS_WrSwt(SSwtS_Id_t NumId, const SSwtS_Val_t *SwtVal)
{

    uint8  stEep;                   /* Return value of Eep functions                              */
    uint16 stBlk;                   /* SSwtSDat block initialisation status                       */
    uint16 OfsId;                   /* Offset of SID                                              */
    bool   stErr;                   /* Error status of switch write operation                     */
    SSwtS_Val_t Val;                /* Value of switch                                            */
    SSwtS_Val_t ValEep;             /* Value of switch                                            */
    uint16 BlkNum[3] = {SSWTS_BLK}; /* SSwtSDat EEP block details                                 */

    /* Check for configured switch */
    if(NumId < SSWTS_NUM_ID_E)
    {
        /* Read the SSwtSDat block initialisation status */
        stBlk = Eep_ReadBlockStatus(SSWTS_BLK);

        /* Value read from EEPRAM only if block initialisation status is ok */
        if((stBlk & EEP_STAT_INI_ORGVAL_MSK) != FALSE)
        {
            /* EEP initialisation is ok */
            stErr = FALSE;

            /* SID Offset Estimation */
            OfsId = BlkNum[1] + SSwtS_CfgTab_cs[NumId-1].byte;

            /* Read the byte containing the switch from EEPRAM */
            stEep = Eep_ReadRam(BlkNum[0],
                                OfsId,
                                sizeof(SSwtS_Val_t), &ValEep);

            /* To avoid MISRA warning */
            PARAM_UNUSED(stEep);

            /* Value to be written into EEPRAM */
            Val = *SwtVal;

            /* Write the value in specified location */
            SrvB_SetBitField(ValEep, SSwtS_CfgTab_cs[NumId-1].bit, SSwtS_CfgTab_cs[NumId-1].size, Val);

            /* Update switch value into EEPRAM */
            stEep = Eep_WriteRam(BlkNum[0],
                                 OfsId,
                                 sizeof(SSwtS_Val_t), &ValEep);

            /* To avoid MISRA warning */
            PARAM_UNUSED(stEep);
        }
        /* Incorrect EEP initialisation, value cannot be written */
        else
        {
            /* Error status set to TRUE */
            stErr = TRUE;
        }
    }
    /* Dummy switch Id, no write possible */
    else
    {
        /* Error status set to TRUE */
        stErr = TRUE;
    }

    /* Return error status */
    return(stErr);
}


#endif
