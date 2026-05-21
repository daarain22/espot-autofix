package rbfsftyhwwdgm;

import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMDeadlineSupervision;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMAliveSupervision;

public class Rbf_SftyHw_WdgM
{ 
	
	WdgMDeadlineSupervision wdgMDeadlineSupervision;
	WdgMAliveSupervision wdgMAliveSupervision;
	
	/* Getter for Deadline Supervision*/ 
	public WdgMDeadlineSupervision getWdgMDeadlineSupervisions() 
	{
		return wdgMDeadlineSupervision;
	}
	/* Setter for Deadline Supervision*/ 
	public void setWdgMDeadlineSupervision(WdgMDeadlineSupervision wdgMDeadlineSupervision2) {
		this.wdgMDeadlineSupervision = wdgMDeadlineSupervision2;
	}
	/* Getter for Alive Supervision*/ 
	public WdgMAliveSupervision getWdgMAliveSupervisions() 
	{
		return wdgMAliveSupervision;
	}
	/* Setter for Alive Supervision*/ 
	public void setWdgMAliveSupervision(WdgMAliveSupervision wdgMAliveSupervision2) {
		this.wdgMAliveSupervision = wdgMAliveSupervision2;
	}
}
