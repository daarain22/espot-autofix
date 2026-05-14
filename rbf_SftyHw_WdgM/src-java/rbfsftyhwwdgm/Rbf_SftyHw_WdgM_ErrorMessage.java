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
</RBHead>
*/
package rbfsftyhwwdgm;

import java.util.Map;

/**********************************************************************************************
 * Class name : Rbf_SftyHw_WdgM_ErrorMessage
 * Description: This Rbf_SftyHw_WdgM_ErrorMessage class contains constructors, getters and setters
 * 	            for the variables declared in this class.
 *********************************************************************************************** */
public class Rbf_SftyHw_WdgM_ErrorMessage 
{
	/*Variables declared for RbaWdgAlvErrorMessage class */
	private String              name;
	private Object              param1;
	private Object              param2;
	private Object              param3;
	private Object              param4;
	private Map<String, Object> paramMap;

	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String), param1 (Object), param2 (Object), param3 (Object), param4 (Object)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name, Object param1, Object param2, Object param3, Object param4) 
	{
		this.name = name;
		this.param1 = param1;
		this.param2 = param2;
		this.param3 = param3;
		this.param4 = param4;
	}
	
	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String), param1 (Object), param2 (Object), param3 (Object)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name, Object param1, Object param2, Object param3) 
	{
		this(name, param1, param2, param3, null);
	}

	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String), param1 (Object), param2 (Object)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name, Object param1, Object param2) 
	{
		this(name, param1, param2, null, null);
	}

	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String), param1 (Object)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name, Object param1) 
	{
		this(name, param1, null, null, null);
	}

	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String), paramMap (Map<String, Object>)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name, Map<String, Object> paramMap) 
	{
		this.name = name;
		this.paramMap = paramMap;
	}

	/***********************************************************************************************
	Constructor Name: Rbf_SftyHw_WdgM_ErrorMessage
	Parameters    	: name (String)
	***********************************************************************************************/
	public Rbf_SftyHw_WdgM_ErrorMessage(String name) 
	{
		this.name = name;
	}

	/* Getter for name*/
	public String getName() 
	{
		return name;
	}
	/* Getter for paramMap*/
	public Map<String, Object> getParamMap()  
	{
		return paramMap;
	}
	/* Getter for param1*/
	public Object getParam1() 
	{
		return param1;
	}
	/* Getter for param2*/
	public Object getParam2() 
	{
		return param2;
	}
	/* Getter for param3*/
	public Object getParam3() 
	{
		return param3;
	}
	/* Getter for param4*/
	public Object getParam4() 
	{
		return param4;
	}

	/* Setter for paramMap*/
	public void setParamMap(Map<String, Object> map) 
	{
		this.paramMap = map;
	}
	/* Setter for param1*/
	public void setParam1(Object param) 
	{
		this.param1 = param;
	}
	/* Setter for param2*/
	public void setParam2(Object param) 
	{
		this.param2 = param;
	}
	/* Setter for param3*/
	public void setParam3(Object param) 
	{
		this.param3 = param;
	}
	/* Setter for param4*/
	public void setParam4(Object param) 
	{
		this.param4 = param;
	}
}



