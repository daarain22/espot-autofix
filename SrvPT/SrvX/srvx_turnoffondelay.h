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

#ifndef _SRVX_TURNOFFONDELAY_H
#define _SRVX_TURNOFFONDELAY_H

/**
 ***************************************************************************************************
 * \moduledescription
 *                      function of TurnOnDelay / TurnOffDelay
 *
 * \scope               API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Debouncing a rising edge.
 *
 * Debouncing a rising edge of bool value.
 *
 * \param       signal      bool input value
 * \param       time        pointer of internal timer value
 * \param       delayTime   parameter of debouncing delay
 * \param       Dt          calling cycle in microsec
 * \return      bool old or input value
 ***************************************************************************************************
 */
#define SrvX_TrnOnDly(signal, time, delayTime, Dt)                          \
                        (                                                   \
                         ((signal) != FALSE)                                \
                        ?                                                   \
						    (											    \
							    ((*(time))<(delayTime))					    \
							    ?									  	    \
									((										\
										((*(time))+=(Dt)),					\
										((*(time))>=(Dt))					\
										?									\
										  (*(time))							\
										:									\
										(									\
											(*(time))=(delayTime)			\
										)									\
									),FALSE)								\
							   :											\
								(*(time) = MAXSINT32,TRUE)					\
						    )												\
						:											 		\
						   ((*(time))=0,FALSE)								\
						)

/**
 ***************************************************************************************************
 * Debouncing a falling edge.
 *
 * Debouncing a falling edge of bool value.
 *
 * \param       signal      bool input value
 * \param       time        pointer of internal timer value
 * \param       delayTime   parameter of debouncing delay
 * \param       Dt          calling cycle in Microseconds
 * \return      bool old or input value
 ***************************************************************************************************
 */
#define SrvX_TrnOffDly(signal, time, delayTime, Dt)                         \
                        (                                                   \
                        ((signal) == FALSE)                                 \
                        ?                                                   \
						(													\
                            ((*(time))<(delayTime))							\
                            ?												\
                            (												\
                                ((*(time))+=(Dt)),							\
                                ((*(time))>=(Dt))							\
                                ?											\
                                    (*(time))								\
                                :											\
                                (											\
                                    (*(time))=(delayTime)					\
                                )											\
                            ),TRUE											\
                            :												\
                               (*(time) = MAXSINT32, FALSE) 				\
						)													\
						:										    		\
						    ((*(time))=0,TRUE)					    		\
						)

/* _SRVX_TURNOFFONDELAY_H */
#endif
