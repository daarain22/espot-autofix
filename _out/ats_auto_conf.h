

#ifndef _ATS_AUTO_CONF_H
#define _ATS_AUTO_CONF_H



/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define ATS_MAX_TST_NUM  23
#define ATS_SPCTMR_SIZE  1
#define ATS_U16_SUPPORT  0
#define ATS_SPCTMR_SUPPORT  0
#define ATS_RCC_SUPPORT  0

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


#ifndef _ATS_CfgDataUINT16TimerNoHeal_s_DEF
#define _ATS_CfgDataUINT16TimerNoHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
} ATS_CfgDataUINT16TimerNoHeal_s;

#endif




#ifndef _ATS_CfgDataUINT16TimerHeal_s_DEF
#define _ATS_CfgDataUINT16TimerHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
    sint32 TmrHeal_C;
} ATS_CfgDataUINT16TimerHeal_s;

#endif




#ifndef _ATS_CfgDataSINT16TimerNoHeal_s_DEF
#define _ATS_CfgDataSINT16TimerNoHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    sint16 LowLim_C;
    sint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    sint16 DfltVal_C;
	sint32 TmrThrshld_C;
	uint8 TmrBehvr_C;
} ATS_CfgDataSINT16TimerNoHeal_s;

#endif




#ifndef _ATS_CfgDataSINT16TimerHeal_s_DEF
#define _ATS_CfgDataSINT16TimerHeal_s_DEF

typedef struct
{
	uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    sint16 LowLim_C;
    sint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    sint16 DfltVal_C;
	sint32 TmrThrshld_C;
    uint8 TmrBehvr_C;
    sint32 TmrHeal_C;
} ATS_CfgDataSINT16TimerHeal_s;

#endif




#ifndef _ATS_CfgDataUint16_s_DEF
#define _ATS_CfgDataUint16_s_DEF

typedef struct
{
    uint8 LimitTypeMsk_C;
    uint8 CnvNorm_C;
    uint16 LowLim_C;
    uint16 UpLim_C;
    sint32 CnvFac_C;
    sint16 CnvOfs_C;
    uint16 DfltVal_C;
} ATS_CfgDataUint16_s;

#endif



/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* IDs for configured ATS tests */
__PRAGMA_USE__ats__10ms__constant__x8__START
extern const uint8 ATS_ID_NOTUSED;

extern const uint8 ACTR_TST_INJ1_ATS;
extern const uint8 ACTR_TST_INJ2_ATS;
extern const uint8 ACTR_TST_INJ3_ATS;
extern const uint8 ACTR_TST_INJ4_ATS;
extern const uint8 ATS_Com_stSoundActr;
extern const uint8 AirCCmprRedTrq_O_D_ATS;
extern const uint8 AirCCmpr_O_D_ATS;
extern const uint8 AltIO_O_D_ATS;
extern const uint8 CByVlvB1_Test;
extern const uint8 CByVlvB2_Test;
extern const uint8 COM_AFCTL_FLTFULL_O_D_ATS;
extern const uint8 EMDmpDig0_O_D_ATS;
extern const uint8 EMDmpDig1_O_D_ATS;
extern const uint8 EMDmpDig2_O_D_ATS;
extern const uint8 EMDmpDig3_O_D_ATS;
extern const uint8 FanPWM0_O_P_ATS;
extern const uint8 Oil_O_D_ATS;
extern const uint8 PHAOCVINTKB1_CTL_ATS;
extern const uint8 PSP_O_P_ATS;
extern const uint8 SCtPmp2_DTYCYC_O_S_ATS;
extern const uint8 SCtPmp2_O_S_ATS;
extern const uint8 SVSLmp_ATS_ID;
extern const uint8 VST_FRK_ATS;

__PRAGMA_USE__ats__10ms__constant__x8__END



extern const ATS_CfgData_s ACTR_TST_INJ1_ATS_ATS;
extern const ATS_CfgData_s ACTR_TST_INJ2_ATS_ATS;
extern const ATS_CfgData_s ACTR_TST_INJ3_ATS_ATS;
extern const ATS_CfgData_s ACTR_TST_INJ4_ATS_ATS;
extern const ATS_CfgData_s SVSLmp_ATS_ID_ATS;




__PRAGMA_USE__ats__10ms__constant__x8__START
extern const uint8 ATS_borderU16Gen;

extern const uint8 ATS_borderSensorNoHeal;
extern const uint8 ATS_borderS16NoHeal;
extern const uint8 ATS_borderU16NoHeal;
extern const uint8 ATS_borderSensorHeal;
extern const uint8 ATS_borderS16Heal;
extern const uint8 ATS_borderU16Heal;
extern const uint8 ATS_borderSensorGen;
extern const uint8 ATS_borderS16Gen;
extern const uint8 ATS_numSpcTmr;

__PRAGMA_USE__ats__10ms__constant__x8__END




#endif /* _ATS_AUTO_CONF_H */
