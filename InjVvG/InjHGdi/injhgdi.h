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

#ifndef _INJHGDI_H
#define _INJHGDI_H

/************************************************************************************************
 * Includes
 ***********************************************************************************************/
#include "injhgdi_conf.h"                   /* Provides INJHGDI_NUMCHL for declaration of ISRs */

/************************************************************************************************
 * Defines
 ***********************************************************************************************/

/************************************************************************************************
 * Types / Enumerators
 ***********************************************************************************************/

/* type to decide wether captured data shall be deleted after data is
   retrieved by InjHGdi_Inj_GetCapVal()
   INJHGDI_KEEPVAL: do not delete the data
   INJHGDI_DELETEVAL: delete the data */
typedef enum
{
    INJHGDI_KEEPVAL,
    INJHGDI_DELETEVAL
}InjHGdi_HandleCapVal_e;

/* enumerator to display unexpected driver behaviour */
typedef enum
{
    INJHGDI_INFO_LOSSCAPDATA = 0,
    INJHGDI_INFO_LOSSCVOMEAS = 1,
    INJHGDI_INFO_BUFFEROVERFLOW = 2
} InjHGdi_InjInfo_e;

/* return value */
typedef enum
{
    INJHGDI_VALID
}InjHGdi_RetVal_e;

/* injection type:
    INJHGDI_AG: injection gets active at an angle event
    INJHGDI_TI: injection gets active at a time event */
typedef enum
{
    INJHGDI_AG,
    INJHGDI_TI
}InjHGdi_InjType_e;

/* aquire valve voltage (CVO):
    INJHGDI_CVO_MEASINJ_NO: do not aquire the injection valve voltage
    INJHGDI_CVO_MEASINJ_YES: aquire the injection valve voltage */
typedef enum
{
    INJHGDI_CVO_MEASINJ_NO,
    INJHGDI_CVO_MEASINJ_YES
}InjHGdi_InjCVOMeas_e;

/* abort angle activation
    INJHGDI_ABORTINJ_NO: deactivate the abort angle check
    INJHGDI_ABORTINJ_YES: activate the abort angle check */
typedef enum
{
    INJHGDI_ABORTINJ_NO,
    INJHGDI_ABORTINJ_YES
}InjHGdi_InjAbort_e;

/* data type to pass data to InjHGdi_Inj_SetData() */
typedef struct
{
    /* channel */
    uint8 chl;
    /* angle or time based injection */
    InjHGdi_InjType_e type;
    /* abort angle active / inactive */
    InjHGdi_InjAbort_e abort_b;
    /* abort angle */
    uint32 InjAgAbort;
    /* reference angle,-time / reference angle,-time - offset time = start angle of injection */
    /* absolute value of the angle clock */
    uint32 InjPosRef;
    /* offset time / reference angle,-time - offset time = start angle of injection */
    sint32 InjTiOffs;
    /* injection time */
    uint32 InjTi;
    /* valve lock time */
    uint32 InjTLock;
    /* number of pulses in a pulse chain */
    uint16 numPls;
    /* pause time for pulse chain */
    uint32 InjTiPlsPause;
    /* measure valve voltage (CVO) */
    InjHGdi_InjCVOMeas_e CVOMeas_b;
} InjHGdi_InjDataSet_t;

/* data type as return value for aquiring captured MCS data */
typedef struct
{
    /* injection ID */
    sint8 injId;
    /* angle in CCU1 angle ticks at the begin of the injection */
    uint32 valAgBg;
    /* injection time in CCU0 time ticks */
    uint32 valTInj;
} InjHGdi_InjCapData_t;

/***********************************************************************************************
 * pass injection data for a new injection.
 *
 * A pointer to an object of type InjHGdi_InjDataSet_t has to be passed.
 * To trigger InjHGdi you must call InjHGdi_Drv_Trig() after InjHGdi_Inj_SetData().
 * InjHGdi_Inj_SetData() can be called more than once before InjHGdi is triggered by InjHGdi_Drv_Trig().
 * Return value is -1 in case you get a buffer overflow.
 * Otherwise you get a unique injection ID [0..127(MAXSINT8)], which must be passed
 * to InjHGdi for example for an update of the injection data.
 *
 * parameter:       InjHGdi_InjDataSet_t*
 * return value:    sint8
 *
 ***********************************************************************************************/
sint8 InjHGdi_Inj_SetData(const InjHGdi_InjDataSet_t *DataSet);

/************************************************************************************************
 * if possible, update the injection time of an already set up injection.
 * parameter injId_u8 is the injection ID retrieved as a return value when setting
 * up an injection by InjHGdi_Inj_SetData().
 *
 * parameter:       uint8 injId_u8
 * parameter:       uint32 injTi_u32, new injection time
 * return value:    void
 *
 ***********************************************************************************************/
void InjHGdi_Inj_UpdTi(uint8 injId_u8, uint32 injTi_u32);

/************************************************************************************************
 * returns the captured data of the injection with ID injId_u8 which is the return value
 * from InjHgdi_Inj_SetData().
 *
 * parameter:       injId_u8:     injection ID
 *                  handleCapVal: INJHGDI_KEEPVAL: injection in the captured data buffer is
 *                                not deleted after reading out the captured data
 *                                INJHGDI_DELETEVAL: injection in the captured data buffer is
 *                                deleted after reading out the captured data

 * return value:    structure containing injId, start angle, start time and end time of the injection
 *                  if injId == -1, the requested injection is not yet finished or alreaady deleted
 *                  in the buffer for captured data.
 *
 ***********************************************************************************************/
InjHGdi_InjCapData_t InjHGdi_Inj_GetCapVal(uint8 injId_u8, InjHGdi_HandleCapVal_e handleCapVal);


/************************************************************************************************
 * set the injection time of all not yet started injections to zero
 *
 * parameter:       void
 * return value:    void
 *
 ************************************************************************************************/
void InjHGdi_Drv_ClrData(void);

/************************************************************************************************
 * no functionality.
 *
 * just for compliance with InjHGdi 4.x.
 * return value is always VALID
 *
 * parameter:       void
 * return value:    InjHGdi_RetVal_e: VALID
 *
 ***********************************************************************************************/
InjHGdi_RetVal_e InjHGdi_Drv_Start(void);

/************************************************************************************************
 * set the booster time TBoost
 *
 * not yet supported
 *
 * parameter:       uint32: booster time [us]
 * return value:    void
 *
 ***********************************************************************************************/
void InjHGdi_Drv_SetTBoost(uint32 TBoost);

/************************************************************************************************
 * returns the number of aborted injections by the abort angle
 * freerunning 32-bit counter
 * counter is reset in InjHGdi_Drv_Init()
 * counter is incremented, if an injection is untimely aborted.
 * This happens, if abort angle functionality is activated and the given
 * injection abort angle occurs before the end of the actuation of an injection valve.
 * Activation of abort angle functionality:
 * InjHGdi_InjDataSet_t.abort_b = INJHGDI_ABORTINJ_YES
 * abort angle: InjHGdi_InjDataSet_t.InjAgAbort

 * \param    void
 * \return   uint32
 *
 ***********************************************************************************************/
uint32 InjHGdi_Drv_GetAbortInjCtr(void);

/************************************************************************************************
 * returns the number of started injections (change from state IDLE to PENDING)
 *
 * freerunning 32-bit counter
 * counter is reset in InjHGdi_Drv_Init()
 * counter is incremented, if state of a channel changes from IDLE to PENDING.
 * \param    void
 * \return   uint32
 *
 ***********************************************************************************************/
uint32 InjHGdi_Drv_GetStartedInjCtr(void);

/************************************************************************************************
 * returns the number of finished injections
 *
 * freerunning 32-bit counter
 * counter is reset in InjHGdi_Drv_Init()
 * counter is incremented in the ISR called if channel state changes from LOCKED to IDLE.
 *
 * \param    void
 * \return   uint32
 *
 ***********************************************************************************************/
uint32 InjHGdi_Drv_GetFinishedInjCtr(void);

/************************************************************************************************
 * function to trigger the driver
 * must be called everytime new data is passed to the driver by InjHGdi_Inj_SetData()
 *
 * \param    void
 * \return   void
 *
 ************************************************************************************************/
void InjHGdi_Drv_Trig(void);

/*************************************************************************************************
 * initialisation of the driver
 * Has to be called if driver shall be reset.
 * MCS channels are immediately reset, all data is getting lost. All channels are set back to IDLE.
 *
 * \param    void
 * \return   void
 *
 ************************************************************************************************/
void InjHGdi_Drv_Init(void);

/*************************************************************************************************
 * Interrupt Service Routines for all channels
 *
 * \param    void
 * \return   void
 *
 ************************************************************************************************/

/*************************************************************************************************
 * service to be called from IVGdiCtl_CvoSigAcq after performed CVO measurement
 *
 * \param    sint8: index of the measured injection
 * \return   void
 *
 *************************************************************************************************/
void InjHGdi_CVOMeasFinished(sint8 injId);
 
/**************************************************************************************************
 * channel specific interrupt services
 *
 * \param    void
 * \return   void
 *
 *************************************************************************************************/
void InjHGdi_Chl0_ISR(void);

#if (INJHGDI_NUMCHL>1)
void InjHGdi_Chl1_ISR(void);
#endif

#if (INJHGDI_NUMCHL>2)
void InjHGdi_Chl2_ISR(void);
#endif

#if (INJHGDI_NUMCHL>3)
void InjHGdi_Chl3_ISR(void);
#endif

#if (INJHGDI_NUMCHL>4)
void InjHGdi_Chl4_ISR(void);
#endif

#if (INJHGDI_NUMCHL>5)
void InjHGdi_Chl5_ISR(void);
#endif

#if (INJHGDI_NUMCHL>6)
void InjHGdi_Chl6_ISR(void);
#endif

#if (INJHGDI_NUMCHL>7)
void InjHGdi_Chl7_ISR(void);
#endif

/*************************************************************************************************
 * S0 synchro process of the driver
 *
 * Has to be called in the 100ms raster.
 * Needed for driver internal background check tasks
 *
 * \param    void
 * \return   void
 *
 *************************************************************************************************/
void InjHGdi_SynS0_Proc(void);

#endif

