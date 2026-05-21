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
#ifndef __CBMARKER_h__
#define __CBMARKER_h__

#include "CBFlashSubBlock.h"


/**
 * Configuration type for a validation or invalidation marker.
 */
typedef struct {
  /**
   * The start address of the marker
   */
  uint32 address;
  /**
   * The length of the marker
   */
  uint32 length;
  /**
   * The pointer to the pattern of the marker.
   * In case the marker is used as a validation marker this will be flashed when marking valid on block level.
   * In case the marker is used as an invalidation marker this will be flashed before erasing the linked sub block
   */
  uint8* pattern;
  /**
   * The sub block in which the marker is located. This is used for faster access only. The information is redundant and could also be
   * found by an algorithm but to reduce code size the extra pointer was included in the design.
   */
  CBFlashSubBlock_ProgConfig_t* belongingSubBlock;
} CBMarker_Marker_t;

#endif
