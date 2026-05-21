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

#include "common.h"
#include "srvx_inf.h"


#ifdef SRVX_ADAPTER_LOCATION
#if (SRVX_ADAPTER_LOCATION != SRVX_LOCATION_INLINE)

    /*
     *******************************************************************************************************************
     * Wrappers to old DS: Callable implementattion
     *******************************************************************************************************************
     */

    sint16 SrvX_IpoCurveS16(sint32 X,const sint16* CURVE)
    {
        return SrvX_IpoCurveS16_inline(X, CURVE);
    }

    sint16 SrvX_IpoMapS16S16(sint32 X,sint32 Y,const sint16* MAP)
    {
        return SrvX_IpoMapS16S16_inline(X, Y, MAP);
    }

    SrvX_SearchRes_t SrvX_DistrSearchS16(sint32 X, sint32 Num,  SrvX_DistribS16_t Distr)
    {
        return SrvX_DistrSearchS16_inline(X, Num, Distr);
    }

    SrvX_SearchRes_t SrvX_DistrSearchS8(sint32 X, sint32 Num,  SrvX_DistribS8_t Distr)
    {
        return SrvX_DistrSearchS8_inline(X, Num, Distr);
    }

    SrvX_SearchRes_t SrvX_DistrSearchU16(sint32 X, sint32 Num,  SrvX_DistribU16_t Distr)
    {
        return SrvX_DistrSearchU16_inline(X, Num, Distr);
    }

    SrvX_SearchRes_t SrvX_DistrSearchU8(sint32 X, sint32 Num,  SrvX_DistribU8_t Distr)
    {
        return SrvX_DistrSearchU8_inline(X, Num, Distr);
    }

    sint16 SrvX_IpoGroupCurveS16(SrvX_SearchRes_t SearchResult, SrvX_ValS16_t CurveVal)
    {
        return SrvX_IpoGroupCurveS16_inline(SearchResult, CurveVal);
    }

    uint8 SrvX_IpoGroupCurveU8(SrvX_SearchRes_t SearchResult, SrvX_ValU8_t CurveVal)
    {
        return SrvX_IpoGroupCurveU8_inline(SearchResult, CurveVal);
    }

    sint16 SrvX_IpoGroupMapS16(SrvX_SearchRes_t SearchResultX, SrvX_SearchRes_t SearchResultY, sint32 N_s32,
                               SrvX_ValS16_t CurveVal)
    {
        return SrvX_IpoGroupMapS16_inline(SearchResultX, SearchResultY, N_s32, CurveVal);
    }

    sint8 SrvX_IpoGroupMapS8(SrvX_SearchRes_t SearchResultX, SrvX_SearchRes_t SearchResultY, sint32 N_s32,
                             SrvX_ValS8_t CurveVal)
    {
        return SrvX_IpoGroupMapS8_inline(SearchResultX, SearchResultY, N_s32, CurveVal);
    }

    uint8 SrvX_IpoGroupMapU8(SrvX_SearchRes_t SearchResultX, SrvX_SearchRes_t SearchResultY, sint32 N_s32,
                             SrvX_ValU8_t CurveVal)
    {
        return SrvX_IpoGroupMapU8_inline(SearchResultX, SearchResultY, N_s32, CurveVal);
    }

    sint16 SrvX_IpoGroupMapS8Extd(SrvX_SearchRes_t XSearchRes, SrvX_SearchRes_t YSearchRes, sint32 Num,
                                  SrvX_ValS8_t MapVal)
    {
        return SrvX_IpoGroupMapS8Extd_inline( XSearchRes, YSearchRes, Num, MapVal);
    }


    /*
     *******************************************************************************************************************
     * Wrappers to old GS: Callable implementattion
     *******************************************************************************************************************
     */

    sint16 kl_ipol_S16(const sint16* CURVE, sint16 X)
    {
        return kl_ipol_S16_inline(CURVE, X);
    }

    sint16 kf_ipol_S16(const sint16* MAP, sint16 X,sint16 Y)
    {
        return kf_ipol_S16_inline(MAP, X, Y);
    }

	#if (SRVX_SST_S16_LOCATION != SRVX_LOCATION_INLINE)
    uint32 SrvX_sst_S16(sint32 X, sint32 Num,  SrvX_DistribS16_t Distr)
    {
        return SrvX_sst_S16_inline(X, Num, Distr);
    }
	#endif
	
	#if (SRVX_SST_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint32 SrvX_sst_U16(sint32 X, sint32 Num,  SrvX_DistribU16_t Distr)
    {
        return SrvX_sst_U16_inline(X, Num, Distr);
    }
	#endif
    uint32 SrvX_sst_S8(sint32 X, sint32 Num,  SrvX_DistribS8_t Distr)
    {
        return SrvX_sst_S8_inline(X, Num, Distr);
    }

    uint32 SrvX_sst_U8(sint32 X, sint32 Num,  SrvX_DistribU8_t Distr)
    {
        return SrvX_sst_U8_inline(X, Num, Distr);
    }

    sint8 gkl_ipol_S8(const sint8 *gkl, uint32 sst_erg)
    {
        return gkl_ipol_S8_inline(gkl, sst_erg);
    }

    sint16 gkl_ipol_S16(const sint16 *gkl, uint32 sst_erg)
    {
        return gkl_ipol_S16_inline(gkl, sst_erg);
    }

    uint8 gkl_ipol_U8(const uint8 *gkl, uint32 sst_erg)
    {
        return gkl_ipol_U8_inline(gkl, sst_erg);
    }

    uint8 gkl_ipol(const uint8 *gkl, uint32 sst_erg)
    {
        return gkl_ipol_inline(gkl, sst_erg);
    }

    uint16 gkl_ipol_U16(const uint16 *gkl, uint32 sst_erg)
    {
        return gkl_ipol_U16_inline(gkl, sst_erg);
    }


    sint16 gkl_nipol_S16(const sint16 *gkl, uint32 sst_erg)
    {
        return gkl_nipol_S16_inline(gkl, sst_erg);
    }

    uint8 gkl_nipol_U8(const uint8 *gkl, uint32 sst_erg)
    {
        return gkl_nipol_U8_inline(gkl, sst_erg);
    }

	sint8 gkl_nipol_S8(const sint8 *gkl, uint32 sst_erg)
    {
        return gkl_nipol_S8_inline(gkl, sst_erg);
    }

    uint8 gkl_nipol(const uint8 *gkl, uint32 sst_erg)
    {
        return gkl_nipol_inline(gkl, sst_erg);
    }

    uint16 gkl_nipol_U16(const uint16 *gkl, uint32 sst_erg)
    {
        return gkl_nipol_U16_inline(gkl, sst_erg);
    }


    uint8 gkf_ipol(const uint8 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
    {
        return gkf_ipol_inline(gkf, anz_y, sstErg_x, sstErg_y);
    }

    uint8 gkf_ipol_U8(const uint8 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
    {
        return gkf_ipol_U8_inline(gkf, anz_y, sstErg_x, sstErg_y);
    }

    sint8 gkf_ipol_S8(const sint8 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
    {
        return gkf_ipol_S8_inline(gkf, anz_y, sstErg_x, sstErg_y);
    }

    sint16 gkf_ipol_S16(const sint16 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
    {
        return gkf_ipol_S16_inline(gkf, anz_y, sstErg_x, sstErg_y);
    }
	
    #if (GKF_IPOL_U16_LOCATION != SRVX_LOCATION_INLINE)
    uint16 gkf_ipol_U16(const uint16 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
    {
        return gkf_ipol_U16_inline(gkf, anz_y, sstErg_x, sstErg_y);
    }
    #endif
	
/* SRVX_ADAPTER_LOCATION */
#endif
#else
    #error SRVX_ADAPTER_LOCATION not defined, look at srvx_conf.h
#endif


 /**
 ***********************************************************************************************************************
 * SrvX_DynIpoCurveS16
 *
 * \brief Interpolation of a curve at a given position X.
 *
 * Method of interpolation can be switched between a curve with
 * - sint16 distribution and sint8 curve values and
 * - sint16 distribuiont and sint16 curve values.
 * Special codesyntax must be used: DynCur_Xs16Ws8, DynCur_Xs16Ws16
 *
 * \param   sint32                              X       Input value
 * \param   const SrvX_DynIpoCurveS16Data_t*    data    Pointer to curve data
 * \return  sint16                                      Result of interpolation
 ***********************************************************************************************************************
 */
sint16 SrvX_DynIpoCurveS16(sint32 X, const SrvX_DynIpoCurveS16Data_t* data)
{
    return (SrvX_DynIpoCurveS16_inline(X,data));
}


/**
 ***********************************************************************************************************************
 * SrvX_DynIpoMapS16
 *
 * \brief Interpolation of a map at a given position X/Y.
 *
 * Method of interpolation can be switched between a map with
 * - two sint16 distributions and sint8 map values and
 * - two sint16 distributions and sint16 map values.
 * Special codesyntax must be used: DynMap_Xs16Ys16Ws8, DynMap_Xs16Ys16Ws16
 *
 * \param   sint32                          X       Input value
 * \param   sint32                          Y       Input value
 * \param   const SrvX_DynIpoMapS16Data_t*  data    Pointer to map data
 * \return  sint16                                  Result of interpolation
 ***********************************************************************************************************************
 */
sint16 SrvX_DynIpoMapS16(sint32 X, sint32 Y, const SrvX_DynIpoMapS16Data_t* data)
{
    return (SrvX_DynIpoMapS16_inline(X,Y,data));
}


/**
 ***********************************************************************************************************************
 * SrvX_DynIpoMapS16
 *
 * \brief Interpolation of a map at a given position X/Y.
 *
 * Method of interpolation can be switched between a map with
 * - two sint16 distributions and sint8 map values and
 * - two sint16 distributions and sint16 map values.
 * Special codesyntax must be used: DynMap_Xs16Ys16Ws8, DynMap_Xs16Ys16Ws16
 *
 * \param   sint32                          X       Input value
 * \param   sint32                          Y       Input value
 * \param   const SrvX_DynIpoMapS16Data_t*  data    Pointer to map data
 * \return  sint16                                  Result of interpolation
 ***********************************************************************************************************************
 */
sint16 SrvX_DynIpoMapS16Extd(sint32 X, sint32 Y, const SrvX_DynIpoMapS16Data_t* data)
{
    return (SrvX_DynIpoMapS16Extd_inline(X,Y,data));
}

/**
 ***********************************************************************************************************************
 * SrvX_IpoMapS16S16S8Extd
 *
 * \brief Interpolation for maps with S16, S16 input and S16 output values.
 *
 * Searches X and Y within MapVal, passes the indexes and ratios of the search results to
 * SrvX_IpoGroupMapU8 and returns the interpolated value.
 *
 * The map vlaues are scaled up by 8, and the rerutned output is also scaled.
 *
 * \param          sint32           X           Input value in x direction
 * \param          sint32           Y           Input value in y direction
 * \param          const sint8*     MapVal      Pointer to a map defined with following structure:
 * \return         sint16                       Returns the interpolated value in the map MapVal at X and Y
 *
 ***********************************************************************************************************************
 */
sint16 SrvX_IpoMapS16S16S8Extd(sint32 X, sint32 Y, const sint8* MapVal)
{
    sint32 xDim_s32;
    sint32 yDim_s32;
    const sint16* xDistr_pcs16;
    const sint16* yDistr_pcs16;
    const sint8*  zValues_pcs8;


    /* Read number of x values */
    xDim_s32 = (sint32)(uint8)MapVal[0];
    /* Read number of y values */
    yDim_s32 = (sint32)(uint8)MapVal[1];
    /* Set pointer to distribution list in x direction */
    xDistr_pcs16 = (const sint16*)(const void*)(&MapVal[2]);
    /* Set pointer to distribution list in y direction */
    yDistr_pcs16 = (const sint16*)(&xDistr_pcs16[xDim_s32]);
    /* Set pointer to map values */
    zValues_pcs8 = &MapVal[2 +  ((xDim_s32 + yDim_s32) * (sint32)sizeof(sint16))];

    return (SrvX_IpoGroupMapS8Extd(SrvX_DistrSearchS16(X, xDim_s32, xDistr_pcs16),
                                      SrvX_DistrSearchS16(Y, yDim_s32, yDistr_pcs16),
                                      yDim_s32,
                                      zValues_pcs8));
}


/**
 ***********************************************************************************************************************
 * SrvX_IpoDeltaFactorU8_Points_X8X16_but_never_use_X32
 *
 * \brief Interpolation between input1 & input2 with factor (uint8 [0..< 1]).
 *
 * input1 & input2 of type 8 or 16 bits (those types are included in sint32)
 * Input1 is returned with factor <= delta.
 * Input2 is returned with factor >= 0xFF - delta
 *
 * This function takes 32 bits as parameters:
 * the reason is the following:
 * We can use the same function for signed/unsigned 8 and 16 bit variables.
 * However, since the isn't any overflow protection, this function mustn't be used with 32 bits variables.
 *
 * This function is never used directly, but always via macros.
 *
 * \param   uint8       delta       Delta between x1 and x2
 * \param   uint8       factor      Ratio for delta
 * \param   sint32      x1          Input value 1
 * \param   sint32      x2          Input value 2
 * \return  sint32                  Result of interpolation
 ***********************************************************************************************************************
 */
sint32 SrvX_IpoDeltaFactorU8_Points_X8X16_but_never_use_X32(uint8 delta, uint8 factor, sint32 x1, sint32 x2)
{
    sint32 result = x1;

    if (factor <= delta)
    {
        /* resutl = x1; */ /* already done at the initialisation */
    }
    else if (factor >= (255u - delta))
    {
        result = x2;
    }
    else
    {
        /* MISRA RULE 37 VIOLATION: result correct within the lower 24 bits */
        result += (((x2 - x1) * (sint32)factor)>>8U);
    }

    /* No overflow, because the result is between x1 and x2 */
    return (result);
}


/*********************************************************************************************************************/
/*********************************************************************************************************************/
/* Old GS specific services ******************************************************************************************/
/*********************************************************************************************************************/
/*********************************************************************************************************************/

/*************************************************************/
/* U8-Gruppenkennfeld ohne Interpolation                     */
/*************************************************************/

uint8 gkf_nipol_U8(const uint8 *gkf, uint32 anz_y, uint32 sstErg_x, uint32 sstErg_y)
{
    uint32  index_x, index_y;

    index_x = sstErg_x >> 16U;
    index_y = sstErg_y >> 16U;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/
    gkf +=  (anz_y * index_x) + index_y;
    return *gkf;
}

/*************************************************************/
/* U8-Kennfeld ohne Interpolation                            */
/*************************************************************/
uint8 kf_nipol_U8(const uint8 *kf, uint8 input_x, uint8 input_y)
{
    uint32 anz_x, anz_y,
           idx_x, idx_y;

    anz_x = *kf;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/	
    kf++;
    anz_y = *kf;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/	
    kf++;

    idx_x = sst_U8 (kf, anz_x, input_x) >> 16U;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/	
    kf   += anz_x;

    idx_y = sst_U8 (kf, anz_y, input_y) >> 16U;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/	
    kf   += anz_y;
	/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/	
    kf   += (idx_x * anz_y) + idx_y;

    return *kf;
}

/*************************************************************/
/*       Variables Totzeitglied mit U16 - Ein- und Ausgang   */
/*************************************************************/
uint16 tot_U16(struct totzeit *totval)
{
    uint16 tTot;

    /* calculation of dsintStatic_w as: dsint = dsint + deltadsint */
    /* with deltadsint = time slot / dead time of the actual input value */

    totval->dsintStatic_w += totval->ds_w;

    /* variable dead time component */
    while (totval->dsintStatic_w >= totval->dsweiter_w)
    {
        *totval->lszStatic_w = totval->input_w;

        if (totval->lszStatic_w > &totval->dtbufStatic_w[0])
        {
			/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/		
            totval->lszStatic_w--;
        }
        else
        {
            totval->lszStatic_w = &totval->dtbufStatic_w[totval->nbuf-1u];
        }

        totval->dsintStatic_w -= totval->dsweiter_w;
    }
    tTot = *totval->lszStatic_w;

    return tTot;
}

uint16 tot2_U16(struct totzeit2 *totval, uint16 input, uint16 ds, uint16 dsWeiter)
{
    uint16 tTot, dsInt;
    uint16 *ptr, *dtbufBeg, *dtbufEnd;

    if(ds > (uint16)MAXSINT16)
    {
        /* limit ds to MAXSINT16 (32767) */
        ds = (uint16)MAXSINT16;
    }

    ptr = totval->lszStatic_w;

    dsInt = totval->dsintStatic_w + ds;

    if (dsInt >= dsWeiter)
    {
        dtbufBeg = totval->dtbufBegStatic_w;
        dtbufEnd = totval->dtbufEndStatic_w;

        do
        {
            *ptr = input;
			/* MISRA RULE 17.4 VIOLATION : Pointer arithmetic has no side effects on the behaviour of the code*/
			/* MISRA RULE 12.13 VIOLATION : The warning no side effects on the behaviour of the code*/

            if (--ptr < dtbufBeg)
            {
                ptr = dtbufEnd;
            }

            dsInt -= dsWeiter;
        }
        while (dsInt > dsWeiter);

        tTot = *ptr;
        totval->lszStatic_w   = ptr;
        totval->dsintStatic_w = dsInt;

        return tTot;
    }
    else
    {
        totval->dsintStatic_w = dsInt;

        return *ptr;
    }
}

/*************************************************************/
/*              U32-low pass 1.order                         */
/*************************************************************/
uint32 tp1_U32(uint16 factor, uint16 InputVal, uint16 hi_LastVal, uint16 lo_LastVal)
{
    uint32 lv, t, res;


    lv = ((uint32)hi_LastVal << 16U) + (uint32)lo_LastVal;

    if (InputVal > hi_LastVal)
    {
        t = (uint32)(InputVal - hi_LastVal) * factor;
        res = lv + t;
    }
    else
    {
        if (InputVal < hi_LastVal)
        {
            t = (uint32)(hi_LastVal - InputVal) * factor;
            res = lv - t;
        }
        else
        {
            res = (uint32)hi_LastVal << 16U;
        }
    }

    return res;
}


/*************************************************************/
/*              S32-low pass 1.order                         */
/*************************************************************/
sint32 tp1_S32(uint16 factor, sint16 InputVal, sint16 hi_LastVal, uint16 lo_LastVal)
{
    sint32 lv, f, res;

	/* MISRA RULE 12.7 VIOLATION: Left shift of input variable with maximum 16Bit
            content can be shifted for 16Bits easily without loosing any information */
    lv = ((sint32)hi_LastVal << 16U) + (sint32)lo_LastVal;

    if (InputVal > hi_LastVal)
    {
        f = (sint32)(InputVal - hi_LastVal) * (sint32)factor;
        res = lv + f;
    }
    else
    {
        if (InputVal < hi_LastVal)
        {
            f = (sint32)(hi_LastVal - InputVal) * (sint32)factor;
            res = lv - f;
        }
        else
        {
		 /* MISRA RULE 12.7 VIOLATION: Left shift of input variable with maximum 16Bit
            content can be shifted for 16Bits easily without loosing any information */
            res = (sint32)hi_LastVal << 16U;
        }
    }

    return res;
}


/*************************************************************/
/*              U16 low pass  1.order                        */
/*************************************************************/
uint16 tp1_U16 (uint16 factor, uint8 InputVal, uint16 LastVal)
{
    uint32 iv, f, t, res;


    iv = (uint32)InputVal * 256UL;
    res = LastVal;

    if (iv > LastVal)
    {
	   /* MISRA RULE 10.1 VIOLATION:  It is taken care that the (iv - LastVal) will always be positive*/	
        f = iv - LastVal;
        t = factor * f;
        t /= 65536UL;
        if (t == 0UL)
        {
            t = 1UL;
        }

        res = LastVal + t;
    }
    else
    {
        if (iv < LastVal)
        {
            f = LastVal - iv;
            t = factor * f;
            t /= 65536UL;
            if (t == 0UL)
            {
                t = 1UL;
            }
            res = LastVal - t;
        }
    }

    return (uint16)res;
}


/*************************************************************/
/*              S16-low pass 1.order                         */
/*************************************************************/
sint16 tp1_S16 (uint16 factor, sint8 InputVal, sint16 LastVal)
{
    sint32 iv;
    sint32 res;
    uint32 f, t;


    iv  = (sint32)InputVal * 256L;
    res = LastVal;

    if (iv > LastVal)
    {
        f   = iv - LastVal;
        t   = factor * f;
        t  /= 65536UL;
        if (t == 0UL)
        {
            t = 1UL;
        }
        res = (sint32)LastVal + (sint32)t;
    }
    else
    {
        if (iv < LastVal)
        {
            f   = LastVal - iv;
            t   = factor * f;
            t  /= 65536UL;
            if (t == 0UL)
            {
                t = 1UL;
            }
            res = (sint32)LastVal - (sint32)t;
        }
    }

    return (sint16)res;
}

/*********************************************************************************/
/* Counter&Timer */
/*********************************************************************************/

uint8 Timer_U8(uint8 *timeCounter)
{
    if(*timeCounter > 0u)
    {
        --(*timeCounter);
    }

    return *timeCounter;
}

uint16 Timer_U16(uint16 *timeCounter)
{
    if(*timeCounter > 0u)
    {
        --(*timeCounter);
    }

    return *timeCounter;
}

uint8 TimerEnabled_U8(uint8 *timeCounter, bool *inOld, bool enable, bool in, uint8 startTime)
{
    if (enable)
    {
        if (*timeCounter > 0u)
        {
            --(*timeCounter);
        }
        else
        {
            if (in && !*inOld)
            {
                *timeCounter = startTime;
            }
        }
    }
    *inOld = in;

    return *timeCounter;
}

uint16 TimerEnabled_U16(uint16 *timeCounter, bool *inOld, bool enable, bool in, uint16 startTime)
{
    if (enable)
    {
        if (*timeCounter > 0u)
        {
            --(*timeCounter);
        }
        else
        {
            if (in && !*inOld)
            {
                *timeCounter = startTime;
            }
        }
    }
    *inOld = in;

    return *timeCounter;
}

uint8 TimerRetriggerEnabled_U8(uint8 *timeCounter, bool *inOld, bool enable, bool in, uint8 startTime)
{
    if (enable)
    {
        if(*timeCounter > 0u)
        {
            --(*timeCounter);
        }
        if(in && !*inOld)
        {
            *timeCounter = startTime;
        }
    }
    *inOld = in;

    return *timeCounter;
}

uint16 TimerRetriggerEnabled_U16(uint16 *timeCounter, bool *inOld, bool enable, bool in, uint16 startTime)
{
    if (enable)
    {
        if(*timeCounter > 0u)
        {
            --(*timeCounter);
        }
        if(in && !*inOld)
        {
            *timeCounter = startTime;
        }
    }
    *inOld = in;

    return *timeCounter;
}


/*********************************************************************************/
/* Delay */
/*********************************************************************************/

bool TurnOnDelay_U8(uint8 *time, bool signal, uint8 delayTime)
{
    uint8 temp = *time;

    if(signal)
    {
        if(temp > 0u)
        {
            --(*time);
        }
    }
    else
    {
        *time=delayTime;
    }

    return (bool)(signal && (temp == 0u));
}

bool TurnOnDelay_U16(uint16 *time, bool signal, uint16 delayTime)
{
    uint16 temp = *time;

    if(signal)
    {
        if(temp > 0u)
        {
            --(*time);
        }
    }
    else
    {
        *time=delayTime;
    }

    return (bool)(signal && (temp == 0u));
}

bool TurnOffDelay_U8(uint8 *time, bool signal, uint8 delayTime)
{
    uint8 temp = *time;

    if(signal)
    {
        *time=delayTime;
    }
    else
    {
        if(temp > 0u)
        {
            --(*time);
        }
    }

    return (bool)(signal || (temp > 0u));
}

bool TurnOffDelay_U16(uint16 *time, bool signal, uint16 delayTime)
{
    uint16 temp = *time;

    if(signal)
    {
        *time=delayTime;
    }
    else
    {
        if(temp > 0u)
        {
            --(*time);
        }
    }

    return (bool)(signal || (temp > 0u));
}

void TurnOnDelayVariable_U8 (struct DELAYVARIABLE_U8 * s, bool signal, uint8 delayTime)
{
    if(signal)
    {
        if(s->time < delayTime)
        {
            s->time++;
        }
        else
        {
            s->outbit = TRUE;
        }
    }
    else
    {
        s->time = 0;
        s->outbit = FALSE;
    }
}

void TurnOnDelayVariable_U16 (struct DELAYVARIABLE_U16 * s, bool signal, uint16 delayTime)
{
    if(signal)
    {
        if(s->time < delayTime)
        {
            s->time++;
        }
        else
        {
            s->outbit = TRUE;
        }
    }
    else
    {
        s->time = 0;
        s->outbit = FALSE;
    }
}

void TurnOffDelayVariable_U8 (struct DELAYVARIABLE_U8 * s, bool signal, uint8 delayTime)
{
    if(signal)
    {
        s->time = 0;
        s->outbit = TRUE;
    }
    else
    {
        if(s->time < delayTime)
        {
            s->time++;
        }
        else
        {
            s->outbit = FALSE;
        }
    }
}

void TurnOffDelayVariable_U16 (struct DELAYVARIABLE_U16 * s, bool signal, uint16 delayTime)
{
    if(signal)
    {
        s->time = 0;
        s->outbit = TRUE;
    }
    else
    {
        if(s->time < delayTime)
        {
            s->time++;
        }
        else
        {
            s->outbit = FALSE;
        }
    }
}

bool TurnOnDelayVariableNoMem_U8 (uint8 *time, uint16 signal, uint8 delayTime)
{
    bool temp;

    if (signal > 0u)
    {
        if (*time < delayTime)
        {
            *time = *time + 1u;
            temp = (FALSE);
        }
        else
        {
            *time = 255u;    /* avoid restart of delay in case of increasing delay time */
            temp = (TRUE);
        }
    }
    else
    {

        *time = 0u;
        temp = (FALSE);
    }

    return (temp);
}

bool TurnOnDelayVariableNoMem_U16 (uint16 * time, uint16 signal, uint16 delayTime)
{
    bool temp;

    if (signal > 0u)
    {

        if (*time < delayTime)
        {
            *time = *time + 1u;
            temp = (FALSE);
        }
        else
        {
            *time = 65535u;  /* avoid restart of delay in case of increasing delay time */
            temp = (TRUE);
        }
    }
    else
    {

        *time = 0;
        temp = (FALSE);
    }

    return (temp);
}

bool TurnOffDelayVariableNoMem_U8 (uint8 * time, uint16 signal, uint8 delayTime)
{
    bool temp;

    if (signal == 0u)
    {

        if(*time != 0u)
        {
            if (*time <= delayTime)
            {
                *time = *time + 1u;
                temp = (TRUE);
            }
            else
            {
                *time = 0u;  /* avoid restart of delay in case of increasing delay time */
                temp = (FALSE);
            }
        }
        else
        {
            temp = (FALSE);
        }
    }
    else
    {

        *time = 1;
        temp = (TRUE);
    }

    return (temp);
}

bool TurnOffDelayVariableNoMem_U16 (uint16 * time, uint16 signal, uint16 delayTime)
{
    bool temp;

    if (signal == 0u)
    {

        if(*time != 0u)
        {
            if (*time <= delayTime)
            {
                *time = *time + 1u;
                temp = (TRUE);
            }
            else
            {
                *time = 0u;  /* avoid restart of delay in case of increasing delay time */
                temp = (FALSE);
            }
        }
        else
        {
            temp = (FALSE);
        }
    }
    else
    {

        *time = 1;
        temp = (TRUE);
    }

    return (temp);
}

/*********************************************************************************/
/* Memory */
/*********************************************************************************/

sint8 Accumulator_S8(sint8 *memory, sint8 in, sint8 mn, sint8 mx)
{
    *memory = SrvB_RangeLimiter_S8_inline(SrvB_Add_S32S32_S8_inline(*memory, in), mn, mx);
    return (*memory);
}

sint16 Accumulator_S16(sint16 *memory, sint16 in, sint16 mn, sint16 mx)
{
    *memory = SrvB_RangeLimiter_S16_inline(SrvB_Add_S32S32_S16_inline(*memory, in), mn, mx);
    return (*memory);
}

sint32 Accumulator_S32(sint32 *memory, sint32 in, sint32 mn, sint32 mx)
{
    *memory = SrvB_RangeLimiter_S32_inline(SrvB_Add_S32S32_S32_inline(*memory, in), mn, mx);
    return (*memory);
}

uint8 Accumulator_U8(uint8 *memory, uint8 in, uint8 mn, uint8 mx)
{
    *memory = SrvB_RangeLimiter_U8_inline(SrvB_Add_U32U32_U8_inline(*memory, in), mn, mx);
    return (*memory);
}

uint16 Accumulator_U16(uint16 *memory, uint16 in, uint16 mn, uint16 mx)
{
    *memory = SrvB_RangeLimiter_U16_inline(SrvB_Add_U32U32_U16_inline(*memory, in), mn, mx);
    return (*memory);
}


/*********************************************************************************/
/* Integrator */
/*********************************************************************************/

void IntegratorK_U16(uint32 *memory, uint16 in, uint16 K)
{
    *memory = SrvB_Add_U32U32_U32_inline(*memory, (uint32)in * K);
}

void IntegratorK_SU16(uint32 *memory, sint16 in, uint16 K)
{
    *memory = SrvB_Add_U32S32_U32_inline(*memory, (sint32)(in * (sint32)K));
}

void IntegratorK_S16(sint32 *memory, sint16 in, uint16 K)
{
    *memory = SrvB_Add_S32S32_S32_inline(*memory, (sint32)(in * (sint32)K));
}

void IntegratorK_S8(sint16 *memory, sint8 in, uint8 K)
{
    *memory = SrvB_Add_S32S32_S16_inline(*memory, (sint32)(in * (sint16)K));
}

void IntegratorKLimited_U16(uint32 *memory, uint16 in, uint16 K, uint16 mn, uint16 mx)
{
    *memory = SrvB_RangeLimiter_U32_inline(SrvB_Add_U32U32_U32_inline(*memory, (uint32)(in * K)),
                                           mn * 65536UL, mx * 65536UL);
}

void IntegratorKLimited_SU16(uint32 *memory, sint16 in, uint16 K, uint16 mn, uint16 mx)
{
    *memory = SrvB_RangeLimiter_U32_inline(SrvB_Add_U32S32_U32_inline(*memory, (sint32)(in * (sint32)K)),
                                           mn * 65536UL, mx * 65536UL);
}

void IntegratorKLimited_S16(sint32 *memory, sint16 in, uint16 K, sint16 mn, sint16 mx)
{
    *memory = SrvB_RangeLimiter_S32_inline(SrvB_Add_S32S32_S32_inline(*memory, (sint32)(in * (sint32)K)),
                                           mn * 65536UL, mx * 65536UL);
}

void IntegratorKLimited_S8(sint16 *memory, sint8 in, uint8 K, sint8 mn, sint8 mx)
{
    *memory = SrvB_RangeLimiter_S16_inline(SrvB_Add_S32S32_S16_inline(*memory, (sint16)(in * (sint16)K)),
                                           mn * 256, mx * 256);
}

void IntegratorT_S16(sint32 *memory, sint16 in, uint16 T)
{
    *memory = SrvB_Add_S32S32_S32_inline(*memory, (sint32)((in * 65536) / (sint32)T));
}

void IntegratorT_S8(sint16 *memory, sint8 in, uint8 T)
{
    *memory = SrvB_Add_S32S32_S16_inline(*memory, (sint32)((in * 256) / (sint16)T));
}

void IntegratorTLimited_S16(sint32 *memory, sint16 in, uint16 T, sint16 mn, sint16 mx)
{
    *memory = SrvB_RangeLimiter_S32_inline(SrvB_Add_S32S32_S32_inline(*memory, (sint32)((sint32)(in * 65536)/ (sint32)T)),
                                           mn * 65536, mx * 65536);
}

void IntegratorTLimited_S8(sint16 *memory, sint8 in, uint8 T, sint8 mn, sint8 mx)
{
    *memory = SrvB_RangeLimiter_S16_inline(SrvB_Add_S32S32_S16_inline(*memory, (sint16)((sint16)(in * 256)/ (sint16)T)),
                                           mn * 256, mx * 256);
}

/*************************************************************/
/*       U16-Integrator mit Begrenzung                       */
/*************************************************************/
uint16 int_U16(uint16 factor, uint16 InputVal, uint16 LastVal, uint16 min, uint16 max)
{
      return (SrvB_RangeLimiter_U16_inline(SrvB_Add_U32U32_U16_inline(((uint32)(factor * InputVal)) >> 16U, LastVal), min, max));
}

/*************************************************************/
/*       S16-Integrator mit Begrenzung                       */
/*************************************************************/
sint16 int_S16(uint16 factor, sint16 InputVal, sint16 LastVal, sint16 min, sint16 max)
{
    return (SrvB_RangeLimiter_S16_inline(SrvB_Add_S32S32_S16_inline((sint32)((sint32)factor * InputVal) / 65536, LastVal),
                                         min, max));
}

/*************************************************************/
/*       S16-Integrator ohne Begrenzung                      */
/*************************************************************/
sint16 int_S16x(uint16 factor, sint16 InputVal, sint16 LastVal)
{
    return (SrvB_Add_S32S32_S16_inline(((sint32)factor * InputVal) / 65536, (sint32)LastVal));
}

/*************************************************************/
/*       S32-Integrator mit Begrenzung                       */
/*************************************************************/
sint32 int_S32(uint16 factor, sint16 InputVal, sint16 hi_LastVal, uint16 lo_LastVal,
               sint16 hi_min, uint16 lo_min, sint16 hi_max, uint16 lo_max)
{
    return (SrvB_RangeLimiter_S32_inline(SrvB_Add_S32S32_S32_inline((sint32)(InputVal * (sint32)factor),
                                                                    (sint32)((hi_LastVal * 65536) + (sint32)lo_LastVal)),
                                         (sint32)((hi_min * 65536) + (sint32)lo_min), (sint32)((hi_max * 65536) + (sint32)lo_max)));
}

/*************************************************************/
/*       U32-Integrator mit Begrenzung                       */
/*************************************************************/
uint32 int_U32(uint16 factor, uint16 InputVal, uint16 hi_LastVal, uint16 lo_LastVal,
               uint16 hi_min, uint16 lo_min, uint16 hi_max, uint16 lo_max)
{
     return (SrvB_RangeLimiter_U32_inline(SrvB_Add_U32U32_U32_inline(InputVal * factor,
                                                                    (uint32)((((uint32)hi_LastVal) << 16U) + lo_LastVal)),
                                         (uint32)((((uint32)hi_min) << 16U) + lo_min), (uint32)((((uint32)hi_max) << 16U) + lo_max)));
}
/*************************************************************/
/*       S32-Integrator ohne Begrenzung                      */
/*************************************************************/
sint32 int_S32x(uint16 factor, sint16 InputVal, sint16 hi_LastVal, uint16 lo_LastVal)
{
    return (SrvB_Add_S32S32_S32_inline((sint32)((sint32)InputVal * factor), (sint32)((hi_LastVal * 65536) + (sint32)lo_LastVal)));
}


/*************************************************************/
/*       U32-Integrator ohne Begrenzung                      */
/*************************************************************/
uint32 int_U32x(uint16 factor, uint16 InputVal, uint16 hi_LastVal, uint16 lo_LastVal)
{
      return (SrvB_Add_U32U32_U32_inline(InputVal * factor, (uint32)((((uint32)hi_LastVal) << 16U) + lo_LastVal)));
}

/*************************************************************/
/*       U32-Integrator mit S16-Eingang und Begrenzung       */
/*************************************************************/
uint32 int_S16U32(uint16 factor, sint16 InputVal, uint16 hi_LastVal, uint16 lo_LastVal, uint16 min, uint16 max)
{
   return (SrvB_RangeLimiter_U32_inline(SrvB_Add_U32S32_U32_inline((uint32)((((uint32)hi_LastVal) << 16U) + lo_LastVal),
                                                                    (sint32)((sint32)factor * InputVal)),
                                         ((uint32)min) << 16U, ((uint32)max) << 16U));

}

/*************************************************************/
/*       U32-Integrator mit S16-Eingang und ohne Begrenzung       */
/*************************************************************/
uint32 int_S16U32x(uint16 factor, sint16 InputVal, uint16 hi_LastVal, uint16 lo_LastVal)
{
     return (SrvB_Add_U32S32_U32_inline((uint32)((((uint32)hi_LastVal) << 16U) + lo_LastVal),(sint32)((sint32)factor * InputVal)));
}


/*********************************************************************************/
/* Lowpass */
/*********************************************************************************/
void LowPassK_S16(sint32 *memory, sint16 in, uint16 K)
{
    sint32 temp = *memory;
    *memory = (sint32)(temp += ((sint32)in - (temp >> 16U))* (sint16)K);
}

void LowPassK_S8(sint16 *memory, sint8 in, uint8 K)
{
    sint32 temp = *memory;
    *memory = (sint16)(temp += ((sint32)in - (temp >> 8U))* (sint16)K);
}

void LowPassK_U16(uint32 *memory, uint16 in, uint16 K)
{
    uint32 temp = (*memory) >> 16U;

    if (in >= temp)
    {
        temp = (*memory) + ((in - temp) * K);
    }
    else
    {
        temp = (*memory) - ((temp - in) * K);
    }
    *memory = temp;
}

void LowPassK_U8(uint16 *memory, uint8 in, uint8 K)
{
    uint32 temp = (*memory) >> 8U;

    if (in >= temp)
    {
        *memory = (uint16)((*memory) + ((in - temp) * K));
    }
    else
    {
        *memory = (uint16)((*memory) - ((temp - in) * K));
    }
}

void LowPassT_S16(sint32 *memory, sint16 in, uint16 T)
{
    sint32 xs = (in)*65536, temp = *memory;
    uint32 dy;

    if (xs != temp)
    {
        if(xs > temp)
        {
            dy = (uint32)(xs - temp) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp += (sint32)dy;
        }
        else
        {
            dy = (uint32)(temp - xs) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp -= (sint32)dy;
        }
        *memory = temp;
    }
}

void LowPassT_S8(sint16 *memory, sint8 in, uint8 T)
{
    sint32 xs = (in)*256, temp = *memory;
    uint32 dy;

    if (xs != temp)
    {
        if(xs > temp)
        {
            dy = (uint32)(xs - temp) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp += (sint32)dy;
        }
        else
        {
            dy = (uint32)(temp - xs) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp -= (sint32)dy;
        }
        *memory = (sint16)temp;
    }
}

void LowPassT_U16(uint32 *memory, uint16 in, uint16 T)
{
    uint32 dy, xs = (uint32)in << 16U, temp = *memory;

    if (xs != temp)
    {
        if(xs > temp)
        {
            dy = (xs - temp) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp += dy;
        }
        else
        {
            dy = (temp - xs) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp -= dy;
        }
        *memory = temp;
    }
}

void LowPassT_U8(uint16 *memory, uint8 in, uint8 T)
{
    uint32 dy, xs = (uint32)in << 8U, temp = *memory;

    if (xs != temp)
    {
        if(xs > temp)
        {
            dy = (xs - temp) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp += dy;
        }
        else
        {
            dy = (temp - xs) / T;
            if (dy == 0UL)
            {
                dy = 1UL;
            }
            temp -= dy;
        }
        *memory = (uint16)temp;
    }
}


/*************************************************************/
/* U8 Kennfeldinterpolation mit U8, U16 Stutzstellen          */
/*************************************************************/
uint8 kf_ipol_U8U16U8 (const uint32 anz_x, const uint8  *xsst,
                       const uint32 anz_y, const uint16 *ysst,
                       const uint8 *werte,
                       uint8  input_x,
                       uint16 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint16* yDistr_pcu16;
    const uint8* zValues_pcu8;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu16 = (((const uint16*)(const void*)(xsst)) + ((anz_x + 1UL) / 2UL));

    /* Set pointer to map values */
    zValues_pcu8 = ((const uint8*)(const void*)((yDistr_pcu16) + anz_y));

    sst_erg_x = sst_U8 (xsst, anz_x, input_x);
    sst_erg_y = sst_U16(yDistr_pcu16, anz_y, input_y);

    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_U8 (zValues_pcu8, anz_y, sst_erg_x, sst_erg_y);
}


/*************************************************************/
/* U8 Kennfeldinterpolation mit S8, U16 Stutzstellen       */
/*************************************************************/
uint8 kf_ipol_S8U16U8 (const uint32 anz_x, const sint8  *xsst,
                       const uint32 anz_y, const uint16 *ysst,
                       const uint8 *werte,
                       sint8  input_x,
                       uint16 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint16* yDistr_pcu16;
    const uint8* zValues_pcu8;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu16 = (((const uint16*)(const void*)(xsst)) + ((anz_x + 1UL) / 2UL));

    /* Set pointer to map values */
    zValues_pcu8 = ((const uint8*)(const void*)((yDistr_pcu16) + anz_y));

    sst_erg_x = sst_S8 (xsst, anz_x, input_x);
    sst_erg_y = sst_U16(yDistr_pcu16, anz_y, input_y);

    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_U8 (zValues_pcu8, anz_y, sst_erg_x, sst_erg_y);
}


/*************************************************************/
/*   U16-Kennfeldinterpolation mit U8, U16 Stutzstellen      */
/*************************************************************/
uint16 kf_ipol_U8U16U16 (const uint32 anz_x, const uint8  *xsst,
                         const uint32 anz_y, const uint16 *ysst,
                         const uint16 *werte,
                         uint8  input_x,
                         uint16 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint16* yDistr_pcu16;
    const uint16* zValues_pcu16;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu16 = (((const uint16*)(const void*)(xsst)) + ((anz_x + 1UL) / 2UL));

    /* Set pointer to map values */
    zValues_pcu16 = ((const uint16*)(const void*)((yDistr_pcu16) + anz_y));

    sst_erg_x = sst_U8 (xsst, anz_x, input_x);
    sst_erg_y = sst_U16(yDistr_pcu16, anz_y, input_y);

    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_U16(zValues_pcu16, anz_y, sst_erg_x, sst_erg_y);
}


/*************************************************************/
/* U16-Kennfeldinterpolation mit S16, U16 Stuetzstellen      */
/*************************************************************/
uint16 kf_ipol_S16U16U16 (const uint32 anz_x, const sint16 *xsst,
                          const uint32 anz_y, const uint16 *ysst,
                          const uint16 *werte,
                          sint16 input_x,
                          uint16 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint16* yDistr_pcu16;
    const uint16* zValues_pcu16;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu16 = (const uint16*)(const void*)(&xsst[anz_x]);

    /* Set pointer to map values */
    zValues_pcu16 = (const uint16*)(const void*) (&xsst[anz_x + anz_y]);

    sst_erg_x = sst_S16(xsst, anz_x, input_x);
    sst_erg_y = sst_U16(yDistr_pcu16, anz_y, input_y);

    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_U16(zValues_pcu16, anz_y, sst_erg_x, sst_erg_y);
}


/*************************************************************/
/* U8-Kennfeldinterpolation mit S8, U8 Stuetzstellen         */
/*************************************************************/
uint8 kf_ipol_S8U8U8 (const uint32 anz_x, const sint8 *xsst,
                      const uint32 anz_y, const uint8 *ysst,
                      const uint8 *werte,
                      sint8 input_x,
                      uint8 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint8* yDistr_pcu8;
    const uint8* zValues_pcu8;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu8 = (const uint8*)(const void*)(&xsst[anz_x]);
    
    /* Set pointer to map values */
    zValues_pcu8 = (const uint8*) (const void*)(&xsst[anz_x + anz_y]);    

    sst_erg_x = sst_S8(xsst, anz_x, input_x);
    sst_erg_y = sst_U8(yDistr_pcu8, anz_y, input_y);
    
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_U8(zValues_pcu8, anz_y, sst_erg_x, sst_erg_y);
}


/*************************************************************
 * kf_ipol_S8U8S16 (...)
 * S16-Kennfeldinterpolation:
 *    sint8  Stutzstelle x
 *    uint8  Stutzstelle y
 *    sint16 Ergebnis
 *************************************************************/
sint16 kf_ipol_S8U8S16 (const uint32 anz_x, const sint8 *xsst,
                        const uint32 anz_y, const uint8 *ysst,
                        const sint16 *werte,
                        sint8 input_x,
                        uint8 input_y)
{
    uint32 sst_erg_x;
    uint32 sst_erg_y;
    const uint8* yDistr_pcu8;
    const sint16* zValues_pcs16;

    /* Set pointer to distribution list in y direction */
    yDistr_pcu8 = (const uint8*)(const void*)(&xsst[anz_x]);
    
    /* Set pointer to map values */
    zValues_pcs16 = (((const sint16*)(const void*)(xsst)) + ((anz_x + anz_y + 1UL) / 2UL)); 

    sst_erg_x = sst_S8 (xsst, anz_x, input_x);
    sst_erg_y = sst_U8 (yDistr_pcu8, anz_y, input_y);

    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*ysst);
    /* MR12 RULE 2.2 VIOLATION:  It is used to avoid compiler warning */
    (void)(*werte);

    return gkf_ipol_S16 (zValues_pcs16, anz_y, sst_erg_x, sst_erg_y);
}

