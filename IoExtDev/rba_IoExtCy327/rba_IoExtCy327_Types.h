/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCY327_TYPES_H
#define RBA_IOEXTCY327_TYPES_H

#include "rba_IoExtCy327_Cfg.h"

typedef WdgIf_Rb_RequestType_tst rba_IoExtCy327_Request_t;
typedef uint8 rba_IoExtCy327_ConfigType;
typedef struct
{
    uint32 diagSensorSupply_u32;                /* sensor supply information                      */
    uint32 diagMainRelay_u32;                   /* MR diagnosis status                            */
    uint32 dSystemTimeLastDeb_u32;              /* for DSM call                                   */
    uint32 dSystemTimeLastSS_u32;               /* for DSM call                                   */
    uint16 dSystemTimeLastDeb2_u16;             /* for DSM call (second chip: CY327_2)            */
    uint16 dSystemTimeLastSS2_u16;              /* for DSM call (second chip: CY327_2)            */
    uint8  ctProcCall_Dia_u8;                   /* process-call counter for cyclic sending        */
    uint8  ctProcCall_PowerGet_u8;              /* process-call counter for cyclic sending        */
    uint8  ActSeq_u8;                           /* flags for sending sequence on next process call*/
    uint8  ActSeq2_u8;              /* flags for sending PWRSetInitReg seq on next process call*/
    uint8  CanStbyOri_u8;                       /* 1 if CAN_STBY is not initialisesed             */
} rba_IoExtCy327_VarChipInfo_t;

typedef struct
{
    uint8 xMrlyVltSplySignalNum_u8;
}rba_IoExtCy327_SignalConfig_tst;

/*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
typedef struct rba_IoExtCy327_RomCh_struct rba_IoExtCy327_RomCh_t;
struct  rba_IoExtCy327_RomCh_struct
{
    const Spi_ChannelType           Id_cu8;                 /* channel id                         */
    Spi_NumberOfDataType            NumData_u16;            /* data length                        */
    const Spi_DataType            * Tx_puo;           /* const pointer to TX buffer of Job/Ch     */
    Spi_DataType                  * Rx_puo;                 /* pointer to RX buffer of Job/Ch     */
};

typedef struct rba_IoExtCy327_RamCh_struct rba_IoExtCy327_RamCh_t;
struct  rba_IoExtCy327_RamCh_struct
{
    const Spi_ChannelType           Id_cu8;                 /* channel id                         */
    Spi_NumberOfDataType            NumData_u16;            /* data length                        */
    Spi_DataType                  * Tx_puo;                 /* pointer to TX buffer of Job/Ch     */
    Spi_DataType                  * Rx_puo;                 /* pointer to RX buffer of Job/Ch     */
};

typedef struct
{
    const rba_IoExtCy327_RomCh_t * Ch_cps;                 /* pointer to first channel           */
    const Spi_SequenceType          Id_cu8;                 /* sequence id                        */
} rba_IoExtCy327_RomSeq_t;

typedef struct
{
    const rba_IoExtCy327_RamCh_t * Ch_cps;                 /* pointer to first channel           */
    const Spi_SequenceType          Id_cu8;                 /* sequence id                        */
} rba_IoExtCy327_RamSeq_t;

typedef struct
{
    rba_IoExtCy327_RamSeq_t         ASWSet_s;
    rba_IoExtCy327_RomSeq_t         DIAGet_s;
    rba_IoExtCy327_RamSeq_t         INISet_s;
    rba_IoExtCy327_RamSeq_t         NVRrd_s;
    rba_IoExtCy327_RamSeq_t         NVRwr_s;
#if ( RBA_IOEXTCY327_CFG_MEM_API == STD_ON )
    rba_IoExtCy327_RamSeq_t         NVRwr1_s;
    rba_IoExtCy327_RamSeq_t         NVRwr2_s;
    rba_IoExtCy327_RamSeq_t         NVRwr3_s;
    rba_IoExtCy327_RamSeq_t         NVRrd1_s;
#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MEM_API == STD_ON) **/
    rba_IoExtCy327_RomSeq_t         PWRGet_s;
#if (RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON)
    rba_IoExtCy327_RomSeq_t         CANMODESet_s;
#endif /* RBA_IOEXTCY327_CFG_CAN_WAKEUP_LOCK_ENABLE_API == STD_ON */
    rba_IoExtCy327_RomSeq_t         QERGet_s;
    rba_IoExtCy327_RomSeq_t         RdInit_s;
#if ( RBA_IOEXTCY327_CFG_STC_API == STD_ON )
    rba_IoExtCy327_RomSeq_t         STCGet_s;
    rba_IoExtCy327_RamSeq_t         STCSet_s;
    rba_IoExtCy327_RamSeq_t         StcConSet_s;
#endif/**End of -- #if (RBA_IOEXTCY327_CFG_STC_API == STD_ON) **/
    rba_IoExtCy327_RamSeq_t         SWRst_s;
    rba_IoExtCy327_RamSeq_t         TI0Set_s;
    rba_IoExtCy327_RamSeq_t         TIMSet_s;
    rba_IoExtCy327_RomSeq_t         WDAGet_s;
    rba_IoExtCy327_RamSeq_t         MRSet_s;
    rba_IoExtCy327_RamSeq_t         PSOFSet_s;
    void                          (* SetupSpiEb_fp)(void);
} rba_IoExtCy327_Device_ct;

typedef struct
{

    rba_IoExtCy327_RamSeq_t         PWRSet_s;
    rba_IoExtCy327_RamSeq_t         PWRSetInitReg_s;
    rba_IoExtCy327_RamSeq_t         STCRegSet_s;
    rba_IoExtCy327_RamSeq_t         TI1Set_s;
    rba_IoExtCy327_RamSeq_t         TI2Set_s;
    void                          (* SetupPbSpiEb_fp)(void);
} rba_IoExtCy327_PbDevice_ct;


typedef struct
{
    const boolean isMrlyOlscgDist_b;                 // is Main relay Open load or short to ground distinction enabled
    const boolean isPremSplSys_b;                    // Permanently supplied system or not
    const uint8   xTstPlsNumMax_u8;                 // Test pulse for EVT
    const uint16  xTstPlsOfftime_u16;                // Off time period for EVT
    const uint16  xTstPlsOntime_u16;                // On time period for EVT
    const boolean isPwrFlrBitRst_b;                  // Powerfailurebit is reset after initialisation.
    const boolean isStcEnabled_b;                    // Condition: stop-counter is enabled in postbuild dataset
    const boolean isSSG1_b;                          // sensor supply G1 exist or not
    const boolean isSSG2_b;                          // sensor supply G2 exist or not
    const boolean isSSG3_b;                          // sensor supply G3 exist or not
    const boolean isInversionEnb_b;                  // Check if Inversion of the signal is configured or not
    const uint16  idSignal_u16;                      // Signal Id for controlling the port pin in Mcu Dio
    const boolean isCanStbyNoChng_b;                 // Can standby is initialised or not.
    const boolean isCanWakeUpSetAllowed_b;           // Can wakup setting allowed via APIs if TRUE
} rba_IoExtCy327_DeviceConfig_tst;

typedef struct
{
    uint8  idWakPin_u8; // Pin number of Wake-up pins on CY327 configured as DIO signal.
} rba_IoExtCy327_DioSignalInfoConfig_tst;
typedef struct
{
    const rba_IoExtCy327_DeviceConfig_tst* const Device_cpcst;             // Device descriptor array
    const rba_IoExtCy327_PbDevice_ct*      const DevicePb_cpcst;           // Spi descirptor array
    const rba_IoExtCy327_VarChipInfo_t*     const Chip_cpcst;              // Chip info
    const rba_IoExtCy327_Device_ct*  Device_cast;
    const rba_IoExtCy327_SignalConfig_tst* const Signal_cast ;             // SignalID for Main relay and Sensor Sply.
    const rba_IoExtCy327_DioSignalInfoConfig_tst* const DioSignalConfig_cast; //Signal information configured by DIOfor
                                                                              // WAKi pin of CY327.
}rba_IoExtCy327_PbConfig_tst;

/*Structure to  handle the COM Error for Main relay*/
typedef struct
{
    uint32 comErrMainRelay_u32;                 /* MR diagnosis COM Error status                  */
}rba_IoExtCy327_ChipError_tst;

#endif




