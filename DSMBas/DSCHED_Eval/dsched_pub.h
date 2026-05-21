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
 * $Filename$ 
 * 
 * $Author$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name$ 
 * $Variant___:$ 
 * $Revision$ 
 * $Typ$ 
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

#ifndef _DSCHED_PUB_H
#define _DSCHED_PUB_H

/**
 ***************************************************************************************************
 * moduledescription
 *                      DSCHED
 *
 * scope                API
 ***************************************************************************************************
 */





/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* define only the masks which are necessary for public use */
#define DSCHED_PHY_MSK          0x80u           /*  Mask for schedStat.phy                         */
#define DSCHED_SCD_MSK          0x40u           /*  Mask for schedStat.scd                         */
#define DSCHED_ACT_MSK          0x04u           /*  Mask for schedStat.act                         */
#define DSCHED_LCK_MSK          0x08u           /*  Mask for schedStat.lok                         */
#define DSCHED_SCD_ZOL_MSK      0x42u           /*  Mask for schedStat.zol and .scd                */


/* definitions to support the old GS interface names */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define setDscReady(fid)                 DSCHED_setReady(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define resetDscReady(fid)               DSCHED_resetReady(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define getDscReady(fid)                 DSCHED_getReadyPub(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define setDscUrgency(fid, val)          DSCHED_setUrgency(fid, val)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define setDscActive(fid)                DSCHED_setActive(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define resetDscActive(fid)              DSCHED_resetActive(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define getDscActive(fid)                DSCHED_getActivePub(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define setDscSleep(fid)                 DSCHED_setSleep(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define getDscInhib(fid)                 DSCHED_getInhib(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define getDscPermission(FId)            DSM_GetDscPermission(FId)

#define FidType                          DSM_FIdType

/* definitions to support the old DS interface names */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_SetDscReady(fid)             DSCHED_setReady(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_ResetDscReady(fid)           DSCHED_resetReady(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_SetDscUrgency(fid, val)      DSCHED_setUrgency(fid, val)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_SetDscActive(fid)            DSCHED_setActive(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_ResetDscActive(fid)          DSCHED_resetActive(fid)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_SetDscSleep(fid)             DSCHED_setSleep(fid)





/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * prototype definitions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSCHED_setUrgency(DSM_FIdType fid, uint8 valUrgency);

void DSCHED_setReady(DSM_FIdType fid);
void DSCHED_resetReady(DSM_FIdType fid);
uint DSCHED_getReadyPub(DSM_FIdType fid);
void DSCHED_setActive(DSM_FIdType fid);
void DSCHED_resetActive(DSM_FIdType fid);
uint DSCHED_getActivePub(DSM_FIdType fid);
void DSCHED_setSleep(DSM_FIdType fid);
uint DSCHED_getInhib(DSM_FIdType fid);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif /* _DSCHED_PUB_H */

