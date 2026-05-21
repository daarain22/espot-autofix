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
 ***********************************************************************************************************************
 * \moduledescription
 *                        Interpolation module for curve and map interpolation
 *
 * \scope                 API
 ***********************************************************************************************************************
 */
 
#ifndef _SRVX_IPO_H
#define _SRVX_IPO_H


/*
 ***********************************************************************************************************************
 *
 * datatypes and structures
 *
 ***********************************************************************************************************************
 */


/* Structure for 32 bit search distribution functionalities */	
typedef struct
{
   uint32 Index_u32;
   uint32 Ratio_u32;
} SrvX_SearchResultU32_t __attribute__ ((aligned (8)));
typedef union
{
   uint64 Temp_u64;
   SrvX_SearchResultU32_t SRes_U32_t;
} SrvX_SearchResultU32_U;



/* SRVX_IPOCURVE_S16_S32_LOCATION */
#if   (SRVX_IPOCURVE_S16_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_IpoCurve_S16_S32(sint16 Xin_s16, sint16 N_s16, const sint16 *X_pcs16, const sint32 *Val_pcs32);

#elif (SRVX_IPOCURVE_S16_S32_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>> 'The function SrvX_IpoCurve_S16_S32 can\'t be inlined: Configuration not supported'

#elif (SRVX_IPOCURVE_S16_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_IpoCurve_S16_S32(sint16 Xin_s16, sint16 N_s16, const sint16 *X_pcs16, const sint32 *Val_pcs32));
#else
    #error >>>> 'Configuration for SrvX_IpoCurve_S16_S32 not supported'

/* SRVX_IPOCURVE_S16_S32_LOCATION */
#endif



/* SRVX_IPOCURVEGROUP_S32_LOCATION */
#if   (SRVX_IPOCURVEGROUP_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_IpoCurveGroup_S32(const SrvX_SearchResultU32_t* const SRes_cpcst, const sint32 *Val_pcs32);

#elif (SRVX_IPOCURVEGROUP_S32_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_IpoCurveGroup_S32 SrvX_IpoCurveGroup_S32_inline

#elif (SRVX_IPOCURVEGROUP_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_IpoCurveGroup_S32(const SrvX_SearchResultU32_t* const SRes_cpcst, const sint32 *Val_pcs32));
#else
    #error >>>> 'Configuration for SrvX_IpoCurveGroup_S32 not supported'

/* SRVX_IPOCURVEGROUP_S32_LOCATION */
#endif


/* SRVX_IPOCURVEGROUPS8_S16_LOCATION */
#if   (SRVX_IPOCURVEGROUPS8_S16_LOCATION == SRVX_LOCATION_CACHED)

    extern sint16 SrvX_IpoCurveGroupS8_S16(const SrvX_SearchResultU16_t* const SRes_cpcst,const sint8 *Val_pcs8);

#elif (SRVX_IPOCURVEGROUPS8_S16_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_IpoCurveGroupS8_S16    SrvX_IpoCurveGroupS8_S16_inline

#elif (SRVX_IPOCURVEGROUPS8_S16_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvX_IpoCurveGroupS8_S16(const SrvX_SearchResultU16_t* const SRes_cpcst,const sint8 *Val_pcs8));
#else
    #error >>>> 'Configuration for SrvX_IpoCurveGroupS8_S16 not supported'

/* SRVX_IPOCURVEGROUPS8_S16_LOCATION */
#endif


/* SRVX_IPOMAP_S16S16_S32_LOCATION */
#if   (SRVX_IPOMAP_S16S16_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_IpoMap_S16S16_S32(sint16 Xin_s16, sint16 Yin_s16, sint16 Nx_s16, sint16 Ny_s16, const sint16 *X_pcs16, const sint16 *Y_pcs16, const sint32 *Val_pcs32);

#elif (SRVX_IPOMAP_S16S16_S32_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>> 'The function SrvX_IpoMap_S16S16_S32 can\'t be inlined: Configuration not supported'

#elif (SRVX_IPOMAP_S16S16_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_IpoMap_S16S16_S32(sint16 Xin_s16, sint16 Yin_s16, sint16 Nx_s16, sint16 Ny_s16, const sint16 *X_pcs16, const sint16 *Y_pcs16, const sint32 *Val_pcs32));
#else
    #error >>>> 'Configuration for SrvX_IpoMap_S16S16_S32 not supported'

/* SRVX_IPOMAP_S16S16_S32_LOCATION */
#endif


/* SRVX_IPOMAP_U16S16S8_S16_LOCATION */
#if   (SRVX_IPOMAP_U16S16S8_S16_LOCATION == SRVX_LOCATION_CACHED)

    extern sint16 SrvX_IpoMap_U16S16S8_S16(uint16 Xin_u16, sint16 Yin_s16, uint16 Nx_u16, uint16 Ny_u16,const uint16 *X_pcu16, const sint16 *Y_pcs16, const sint8 *Val_pcs8);

#elif (SRVX_IPOMAP_U16S16S8_S16_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>> 'The function SrvX_IpoMap_U16S16S8_S16 can\'t be inlined: Configuration not supported'

#elif (SRVX_IPOMAP_U16S16S8_S16_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvX_IpoMap_U16S16S8_S16(uint16 Xin_u16, sint16 Yin_s16, uint16 Nx_u16, uint16 Ny_u16,const uint16 *X_pcu16, const sint16 *Y_pcs16, const sint8 *Val_pcs8));
#else
    #error >>>> 'Configuration for SrvX_IpoMap_U16S16S8_S16 not supported'

/* SRVX_IPOMAP_U16S16S8_S16_LOCATION */
#endif


/* SRVX_IPOMAPGROUP_S32_LOCATION */
#if   (SRVX_IPOMAPGROUP_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern sint32 SrvX_IpoMapGroup_S32(const SrvX_SearchResultU32_t* const SResX_cpcst, const SrvX_SearchResultU32_t* const SResY_cpcst, uint16 N_u16, const sint32 *Val_pcs32);

#elif (SRVX_IPOMAPGROUP_S32_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_IpoMapGroup_S32 SrvX_IpoMapGroup_S32_inline

#elif (SRVX_IPOMAPGROUP_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint32 SrvX_IpoMapGroup_S32(const SrvX_SearchResultU32_t* const SResX_cpcst, const SrvX_SearchResultU32_t* const SResY_cpcst, uint16 N_u16, const sint32 *Val_pcs32));
#else
    #error >>>> 'Configuration for SrvX_IpoMapGroup_S32 not supported'

/* SRVX_IPOMAPGROUP_S32_LOCATION */
#endif


/* SRVX_IPOMAPGROUPS8_S16_LOCATION */
#if   (SRVX_IPOMAPGROUPS8_S16_LOCATION == SRVX_LOCATION_CACHED)

    extern sint16 SrvX_IpoMapGroupS8_S16(const SrvX_SearchResultU16_t* const SResX_cpcst,const SrvX_SearchResultU16_t* const SResY_cpcst,uint16 N_u16, const sint8 *Val_pcs8);

#elif (SRVX_IPOMAPGROUPS8_S16_LOCATION == SRVX_LOCATION_INLINE)

    #define SrvX_IpoMapGroupS8_S16     SrvX_IpoMapGroupS8_S16_inline

#elif (SRVX_IPOMAPGROUPS8_S16_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern sint16 SrvX_IpoMapGroupS8_S16(const SrvX_SearchResultU16_t* const SResX_cpcst,const SrvX_SearchResultU16_t* const SResY_cpcst,uint16 N_u16, const sint8 *Val_pcs8));
#else
    #error >>>> 'Configuration for SrvX_IpoMapGroupS8_S16 not supported'

/* SRVX_IPOMAPGROUPS8_S16_LOCATION */
#endif


/* SRVX_SEARCHDISTR_S16_S32_LOCATION */
#if   (SRVX_SEARCHDISTR_S16_S32_LOCATION == SRVX_LOCATION_CACHED)

    extern void SrvX_SearchDistr_S16_S32(SrvX_SearchResultU32_t* const SRes_cpst, sint16 Xin_s16, sint16 N_s16, const sint16* X_pcs16);

#elif (SRVX_SEARCHDISTR_S16_S32_LOCATION == SRVX_LOCATION_INLINE)

    #error >>>>'The function SrvX_SearchDistr_S16_S32 can\'t be inlined: Configuration not supported'

#elif (SRVX_SEARCHDISTR_S16_S32_LOCATION == SRVX_LOCATION_SPRAM)

    MEMLAY_USE_SPRAM_CODE(extern void SrvX_SearchDistr_S16_S32(SrvX_SearchResultU32_t* const SRes_cpst, sint16 Xin_s16, sint16 N_s16, const sint16* X_pcs16));
#else
    #error >>>>'Configuration for SrvX_SearchDistr_S16_S32 not supported'

/* SRVX_SEARCHDISTR_S16_S32_LOCATION */
#endif

/* _SRVX_IPO_H   */
#endif

