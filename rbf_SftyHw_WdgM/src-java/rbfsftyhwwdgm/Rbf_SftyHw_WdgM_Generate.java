package rbfsftyhwwdgm;

import java.time.Year;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.HashSet;
import java.util.List;
import java.util.Map;
import java.util.Set;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

import com.bosch.bct.javaaction.accessors.IReferenceParameter;
import com.bosch.bct.javaaction.context.interfaces.IContext;
import com.bosch.bct.javaaction.context.interfaces.IInputFile;
import com.bosch.bct.javaaction.context.interfaces.IJavaAction;
import com.bosch.bct.javaaction.context.interfaces.ILog;
import com.bosch.bct.javaaction.context.interfaces.IOutputFile;


import ecucvalues.EcucValues;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMAliveSupervision;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMDeadlineSupervision;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMExternalLogicalSupervision;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMExternalLogicalSupervision.WdgMExternalTransition;
import ecucvalues.WdgM.WdgMGeneral;
import ecucvalues.WdgM.WdgMGeneral.WdgMSupervisedEntity;
import ecucvalues.WdgM.WdgMGeneral.WdgMSupervisedEntity.WdgMCheckpoint;
import ecucvalues.WdgM.WdgMGeneral.WdgMSupervisedEntity.WdgMInternalTransition;

/**********************************************************************************************
 * Class name : Rbf_SftyHw_WdgM_Generate
 * Description: This Rbf_SftyHw_WdgM_Generate class implements IJavaAction context that contains all
 *              input/output files,logging utilities as well as access to models.
 *********************************************************************************************** */
public class Rbf_SftyHw_WdgM_Generate implements IJavaAction
{
	static ILog log;
    public static int YEAR = Year.now().getValue();
    WdgMDeadlineSupervision wdgMDeadlineSupervision;
    WdgMAliveSupervision wdgMAliveSupervision;
    String Dest_CP_Ref = "\0";

	@Override
	public void run(IContext pContext)
	{
		log =pContext.getLog();
		log.info("[Rbf_SftyHw_WdgM_Generate] action started");
		EcucValues ecucValues = pContext.getModel(EcucValues.class);
		try
		{
			generateHeader_rbf_SftyHw_WdgM_Hook_RteCfg_h(pContext,ecucValues);
			generateHeader_rbf_SftyHw_WdgM_Hook_c(pContext,ecucValues);
			generateHeader_rbf_SftyHw_WdgM_Cfg_BSWMD_arxml(pContext,ecucValues);
			log.info("[Rbf_SftyHw_WdgM_Generate] action ended");
		}
		catch(Exception e)
		{
			e.printStackTrace();
		}
		
	}
	/**********************************************************************************************
	Function Name : generateHeader_rbf_SftyHw_WdgM_Hook_c
	Description   : To generate output file 'rbf_SftyHw_WdgM_Hook.c' by using freemarker template 
				    file rbf_SftyHw_WdgM_Hook_c.ftl as input.
	Parameters    : IContext, EcucValues
	***********************************************************************************************/
	private void generateHeader_rbf_SftyHw_WdgM_Hook_c( IContext pContext, EcucValues ecucValues)
	{
		log.info("[generateHeader_rbf_SftyHw_WdgM_Hook_c] function started");
		Map<String , Object> dataModel = new HashMap<>();
		dataModel.put("YEAR", YEAR);
		
		WdgMGeneral wdgmGeneral = ecucValues.getWdgM().getWdgMGeneral();      							/*Create a new ArrayList to store the WdgM General.*/
		List<String> Deadline_Runnable_List=new ArrayList<String>();                     				/*Create a new ArrayList to store the alive runnables*/
		List<String> Alive_Runnable_List=new ArrayList<String>();                          				/*Create a new ArrayList to store the alive runnables*/
		List<WdgMMode> wdgm_modes=ecucValues.getWdgM().getWdgMConfigSet().getWdgMModes(); 				/*Create a new ArrayList to store the modes.*/
		
		List<String> Runnable_List = new  ArrayList<String>();											/*Create a new ArrayList to store the runnables.*/
		List<String> Runnable_CommonElements_List = new  ArrayList<String>();    						/*Create a new ArrayList to store the runnables contain same elements.*/
		List<String> Runnable_DifferentElements_List = new  ArrayList<String>(); 						/*Create a new ArrayList to store the runnables contain different elements.*/
		
		List<String> Deadline_StartCP_Ref_List = new ArrayList<>();										/*Create a new ArrayList to store the deadline start checkpoint reference details. */ 
		List<String> Deadline_StopCP_Ref_List = new ArrayList<>();										/*Create a new ArrayList to store the deadline stop checkpoint reference details. */
		List<String> Alive_CP_Ref_List = new ArrayList<>();												/*Create a new ArrayList to store the alive checkpoint reference details. */
		
		List<String> Deadline_StartCP_List = new ArrayList<>();											/*Create a new ArrayList to store the deadline start checkpoint details. */ 
		List<String> Deadline_StopCP_List = new ArrayList<>();											/*Create a new ArrayList to store the deadline stop checkpoint details. */ 
		List<String> Alive_CP_List = new ArrayList<>();													/*Create a new ArrayList to store the alive start checkpoints reference details. */ 
		
		List<String> Checkpoints_List = new ArrayList<String>();										/*Create a new ArrayList to store the checkpoint names*/
		List<String> CP_Start_List = new  ArrayList<String>();											/*Create a new ArrayList to store the checkpoint names*/
		List<String> Checkpoints_startList = new ArrayList<>();       								    /*Create a new ArrayList to store the checkpoint names ending with "_Strt"*/
		List<String> Checkpoints_endList = new ArrayList<>();											/*Create a new ArrayList to store the checkpoint names ending with "_End"*/
		List<String> Checkpoint_DifferentElements_List = new  ArrayList<String>();						/*Create a new ArrayList to store the checkpoint contain different elements.*/
		List<String> Checkpoint_CommonElements_List = new  ArrayList<String>();							/*Create a new ArrayList to store the checkpoint contain same elements.*/
		
		List<String> Deadline_Ini_Runnable_List=new ArrayList<String>();                     			/*Create a new ArrayList to store the alive runnables*/
		List<String> Alive_Ini_Runnable_List=new ArrayList<String>();                          			/*Create a new ArrayList to store the alive runnables*/
		
		List<String> Runnable_Ini_List = new  ArrayList<String>();										/*Create a new ArrayList to store the runnables.*/
		List<String> Runnable_Ini_CommonElements_List = new  ArrayList<String>();    					/*Create a new ArrayList to store the runnables contain same elements.*/
		List<String> Runnable_Ini_DifferentElements_List = new  ArrayList<String>(); 					/*Create a new ArrayList to store the runnables contain different elements.*/
		
		List<String> Deadline_Ini_StartCP_Ref_List = new ArrayList<>();									/*Create a new ArrayList to store the deadline start checkpoint reference details. */ 
		List<String> Deadline_Ini_StopCP_Ref_List = new ArrayList<>();									/*Create a new ArrayList to store the deadline stop checkpoint reference details. */
		List<String> Alive_Ini_CP_Ref_List = new ArrayList<>();											/*Create a new ArrayList to store the alive checkpoint reference details. */
		
		List<String> Deadline_Ini_StartCP_List = new ArrayList<>();										/*Create a new ArrayList to store the deadline start checkpoint details. */ 
		List<String> Deadline_Ini_StopCP_List = new ArrayList<>();										/*Create a new ArrayList to store the deadline stop checkpoint details. */ 
		List<String> Alive_Ini_CP_List = new ArrayList<>();												/*Create a new ArrayList to store the alive start checkpoints reference details. */ 
		
		List<String> Checkpoints_Ini_List = new ArrayList<String>();									/*Create a new ArrayList to store the checkpoint names*/
		List<String> CP_Start_Ini_List = new  ArrayList<String>();										/*Create a new ArrayList to store the checkpoint names*/
		List<String> Checkpoints_Ini_startList = new ArrayList<>();       								/*Create a new ArrayList to store the checkpoint names ending with "_Strt"*/
		List<String> Checkpoints_Ini_endList = new ArrayList<>();										/*Create a new ArrayList to store the checkpoint names ending with "_End"*/
		List<String> Checkpoint_Ini_DifferentElements_List = new  ArrayList<String>();					/*Create a new ArrayList to store the checkpoint contain different elements.*/
		List<String> Checkpoint_Ini_CommonElements_List = new  ArrayList<String>();						/*Create a new ArrayList to store the checkpoint contain same elements.*/
		
		List<String> Supervised_Entity_List = new ArrayList<>();										/*Create a new ArrayList to store the SE names*/
		List<String> SE_List = new ArrayList<>();														/*Create a new ArrayList to store the SE names*/
		List<String> supervised_Entitys = new ArrayList<>();             								/*Create a new ArrayList to store the SE names*/

		List<String> Supervised_Entity_Ini_List = new ArrayList<>();									/*Create a new ArrayList to store the SE names*/
		List<String> SE_Ini_List = new ArrayList<>();													/*Create a new ArrayList to store the SE names*/
		List<String> supervised_Entitys_Ini = new ArrayList<>();             							/*Create a new ArrayList to store the SE names*/

		
		int deadlinesupervision_size = 0;				  										     	/*Get the size of the Deadline supervision*/
		int alivesupervision_size = 0;					   										    	/*Get the size of the Alive supervision*/
		int external_logicalsupervision_size = 0;					   							    	/*Get the size of the External Logical supervision*/
		
		int deadlinesupervision_ini_size = 0;				  										    /*Get the size of the Deadline supervision*/
		int alivesupervision_ini_size = 0;					   										    /*Get the size of the Alive supervision*/
		int external_logicalsupervision_ini_size = 0;													/*Get the size of the External Logical supervision*/
		
		List<String> Ext_Transition_StartPt_List = new ArrayList<>();									/*Create a new ArrayList to external transition start point names*/
	    List<String> Ext_Transition_EndPt_List = new ArrayList<>();										/*Create a new ArrayList to external transition end point names*/
	    List<String> Ext_Transition_CPStrt_List = new ArrayList<>();									/*Create a new ArrayList to external transition checkpoint start point names*/
	    List<String> Ext_Transition_SEStrt_List = new ArrayList<>();									/*Create a new ArrayList to external transition Supervised Entity start point names*/
	    List<String> Ext_Transition_CPEnd_List = new ArrayList<>();										/*Create a new ArrayList to external transition checkpoint end point names*/
	    List<String> Ext_Transition_SEEnd_List = new ArrayList<>();										/*Create a new ArrayList to external transition Supervised Entity end point names*/
	    
	    List<String> Ext_Transition_Final_StrtPt = new ArrayList<>();									/*Create a new ArrayList to external transition final start point names*/
	    List<String> Ext_Transition_Final_EndPt = new ArrayList<>();									/*Create a new ArrayList to external transition final end point names*/
	    List<String> Ext_Transition_Final_CPStrt = new ArrayList<>();									/*Create a new ArrayList to external transition final checkpoint start point names*/
	    List<String> Ext_Transition_Final_CPEnd = new ArrayList<>();									/*Create a new ArrayList to external transition final supervised entity start point names*/
	    List<String> Ext_Transition_Final_SEStrt = new ArrayList<>();									/*Create a new ArrayList to external transition final checkpoint end point names*/
	    List<String> Ext_Transition_Final_SEEnd = new ArrayList<>();									/*Create a new ArrayList to external transition final supervised entity end point names*/
	   
	    
	    List<String> Int_Transition_StartPt_List = new ArrayList<>();									/*Create a new ArrayList to internal transition start point names*/
        List<String> Int_Transition_EndPt_List = new ArrayList<>();										/*Create a new ArrayList to internal transition end point names*/
        List<String> Int_Transition_CPStrt_List = new ArrayList<>();									/*Create a new ArrayList to internal transition checkpoint start point names*/
        List<String> Int_Transition_SEStrt_List = new ArrayList<>();									/*Create a new ArrayList to internal transition supervised Entity start point names*/
        List<String> Int_Transition_CPEnd_List = new ArrayList<>();										/*Create a new ArrayList to internal transition checkpoint end point names*/
        List<String> Int_Transition_SEEnd_List = new ArrayList<>();										/*Create a new ArrayList to internal transition supervised entity end point names*/
        
        List<String> Int_Transition_Final_StrtPt = new ArrayList<>();									/*Create a new ArrayList to internal transition final start point names*/
        List<String> Int_Transition_Final_EndPt = new ArrayList<>();									/*Create a new ArrayList to internal transition final end point names*/
        List<String> Int_Transition_Final_CPStrt = new ArrayList<>();									/*Create a new ArrayList to internal transition final checkpoint start point names*/
        List<String> Int_Transition_Final_SEStrt = new ArrayList<>();									/*Create a new ArrayList to internal transition final supervised entity start point names*/
        List<String> Int_Transition_Final_CPEnd = new ArrayList<>();									/*Create a new ArrayList to internal transition final checkpoint end point names*/
        List<String> Int_Transition_Final_SEEnd = new ArrayList<>();									/*Create a new ArrayList to internal transition final supervised entity end point names*/
		
	    /**********************************************************************************************
		                        Alive and Deadline Supervision List Details
		***********************************************************************************************/
        /*Get the all mode details from WdgM modes and count the supervision */  
		for (WdgMMode  wdgm_Mode : wdgm_modes ) 
		{
			String mode = wdgm_Mode.getShortName();
			if(mode.equals("Initial"))
			{
				/*Get the alive supervision count for initial mode*/
				alivesupervision_ini_size = alivesupervision_ini_size + wdgm_Mode.getWdgMAliveSupervisions().size();
				/*Get the deadline supervision count for initial mode*/
				deadlinesupervision_ini_size = deadlinesupervision_ini_size + wdgm_Mode.getWdgMDeadlineSupervisions().size();
			}
			else
			{
				/*Get the alive supervision count for run mode*/
				alivesupervision_size = alivesupervision_size + wdgm_Mode.getWdgMAliveSupervisions().size();
				/*Get the deadline supervision count for run mode*/
				deadlinesupervision_size = deadlinesupervision_size + wdgm_Mode.getWdgMDeadlineSupervisions().size();
			}
		}
		for (WdgMMode  wdgm_Mode : wdgm_modes ) 
		{
			/*Get the logical supervision count for all modes*/
			external_logicalsupervision_size = external_logicalsupervision_size + wdgm_Mode.getWdgMDeadlineSupervisions().size();
		
		}
		/* Check both the alivesupervision_size and deadlinesupervision_size should be non-zero*/
		if((alivesupervision_size != 0) && (deadlinesupervision_size !=0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				String mode = wdgm_mode.getShortName();
				if(!(mode.equals("Initial")))
				{
					/*Iterating over each Deadline Supervision in the current WdgMMode*/
					for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
					{
						/*Split the deadline supervision into individual words */
						List<String> Deadline_Runnable_words = wordByWordSplit(DeadlineSupervision.getShortName());
						log.info("Deadline_Runnable_words"+ Deadline_Runnable_words);
                    
						/* Initialize sets to store common words between Deadline Supervision and Deadline Start CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Initialize sets to store common words between Deadline Supervision and Deadline Stop CP reference */
						Set<String> commonWord = new HashSet<>();
                    
						/* Loop through each IReferenceParameter in WdgMDeadlineStartRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_StartCheckPoint : DeadlineSupervision.getWdgMDeadlineStartRefs())
						{
							/*Split the deadline start checkpoint reference into individual words */
							List<String> Deadline_StartCP_words = wordByWordSplit(Deadline_StartCheckPoint.getTargetShortName());
							log.info("Deadline_StartCP_words" + Deadline_StartCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Runnable_word : Deadline_Runnable_words)
							{
								/* Loop through each word in Deadline_StartCP_word */
								for (String Deadline_StartCP_word : Deadline_StartCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StartCP_word */
									if (Deadline_Runnable_word.equals(Deadline_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Deadline_Runnable_word);
									}
								}
							}
							/* Add the short name of the Deadline start checkpoint reference to the Deadline_StartCP_Ref_List */
							Deadline_StartCP_Ref_List.add(Deadline_StartCheckPoint.getTargetShortName());
						}
						/* Loop through each IReferenceParameter in WdgMDeadlineStopRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_StopCheckPoint : DeadlineSupervision.getWdgMDeadlineStopRefs())
						{
							/*Split the deadline stop checkpoint reference into individual words */
							List<String> Deadline_StopCP_words = wordByWordSplit(Deadline_StopCheckPoint.getTargetShortName());
							log.info("Deadline_StopCP_words" + Deadline_StopCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Runnable_word : Deadline_Runnable_words)
							{
								/* Loop through each word in Deadline_StopCP_word */
								for (String Deadline_StopCP_word : Deadline_StopCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StopCP_word */
									if (Deadline_Runnable_word.equals(Deadline_StopCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWord.add(Deadline_Runnable_word);
									}
								}
							}
							/* Add the short name of the Deadline stop checkpoint reference to the Deadline_StopCP_Ref_List */
							Deadline_StopCP_Ref_List.add(Deadline_StopCheckPoint.getTargetShortName());
						}
					
						if ((commonWords.size() >= 2) && (commonWord.size() >= 2)) 
						{
							/*Add the short name of the Deadline Supervision to the Deadline_Runnable_List*/
							Deadline_Runnable_List.add(DeadlineSupervision.getShortName());
                    	
						} 
						else 
						{
							/*Deadline Start and Stop Checkpoint reference is configured incorrectly.*/
						}

				  }
			
				  /*Iterating over each Alive Supervision in the current WdgMMode*/
				  for (WdgMAliveSupervision AliveSupervision:wdgm_mode.getWdgMAliveSupervisions())
				  {
					/*Split the alive supervision into individual words */
					List<String> Alive_Runnable_words = wordByWordSplit(AliveSupervision.getShortName());
		            log.info("Alive_Runnable_words"+ Alive_Runnable_words);
		            /* Initialize sets to store common words between Alive Supervision and Alive CP reference  */
		            Set<String> commonWords = new HashSet<>();
		            /* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
		            for (IReferenceParameter AliveCheckPoint : AliveSupervision.getWdgMAliveSupervisionCheckpointRefs()) 
		            {
		            	/*Split the alive checkpoint reference into individual words */
		            	List<String> Alive_CP_words = wordByWordSplit(AliveCheckPoint.getTargetShortName());
		                log.info("Alive_CP_words" + Alive_CP_words);
		                /* Loop through each word in Alive_Runnable_word */
		                for (String Alive_Runnable_word : Alive_Runnable_words)
		                {
		                	/* Loop through each word in Alive_StartCP_word */
		                   for (String Alive_StartCP_word : Alive_CP_words) 
		                   {
		                	   /* Check if there is a match between Alive_Runnable_words and Alive_StartCP_word */
		                      if (Alive_Runnable_word.equals(Alive_StartCP_word))
		                      {
		                    	  /* Add the matching word to the commonWords set */
		                          commonWords.add(Alive_Runnable_word);
		                          
		                      }
		                   }
		                }
		                /* Add the short name of the Alive checkpoint reference to the Alive_CP_Ref_List */
		                Alive_CP_Ref_List.add(AliveCheckPoint.getTargetShortName());
		             }
		             
		             if (commonWords.size() >= 2)  
		             {
		            	 /*Add the short name of the Alive Supervision to the Alive_Runnable_List*/
		                 Alive_Runnable_List.add(AliveSupervision.getShortName());  
		             } 
		             else 
		             {
		            	 /*Alive Checkpoint reference is configured incorrectly.*/
		             }
				 }
			 }
		  }
		}
		/* Check alivesupervision_size should be zero and deadlinesupervision_size should be non-zero*/
		else if ((alivesupervision_size == 0) && (deadlinesupervision_size !=0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{ 
				String mode = wdgm_mode.getShortName();
				if(!(mode.equals("Initial")))
				{
					/*Iterating over each Deadline Supervision in the current WdgMMode*/
					for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
					{
						/*Split the deadline supervision into individual words */
						List<String> Deadline_Runnable_words = wordByWordSplit(DeadlineSupervision.getShortName());
						log.info("Deadline_Runnable_words"+ Deadline_Runnable_words);
                    
						/* Initialize sets to store common words between Deadline Supervision and Deadline Start CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Initialize sets to store common words between Deadline Supervision and Deadline Stop CP reference */
						Set<String> commonWord = new HashSet<>();
                    
						/* Loop through each IReferenceParameter in WdgMDeadlineStartRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_StartCheckPoint : DeadlineSupervision.getWdgMDeadlineStartRefs())
						{
							/*Split the deadline start checkpoint reference into individual words */
							List<String> Deadline_StartCP_words = wordByWordSplit(Deadline_StartCheckPoint.getTargetShortName());
							log.info("Deadline_StartCP_words" + Deadline_StartCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Runnable_word : Deadline_Runnable_words)
							{
								/* Loop through each word in Deadline_StartCP_word */
								for (String Deadline_StartCP_word : Deadline_StartCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StartCP_word */
									if (Deadline_Runnable_word.equals(Deadline_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Deadline_Runnable_word);
                                    
									}
								}
							}
							/* Add the short name of the Deadline Start checkpoint reference to the Deadline_StartCP_Ref_List */
							Deadline_StartCP_Ref_List.add(Deadline_StartCheckPoint.getTargetShortName());
						}
						/* Loop through each IReferenceParameter in WdgMDeadlineStopRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_StopCheckPoint : DeadlineSupervision.getWdgMDeadlineStopRefs())
						{
							/*Split the deadline stop checkpoint reference into individual words */
							List<String> Deadline_StopCP_words = wordByWordSplit(Deadline_StopCheckPoint.getTargetShortName());
							log.info("Deadline_StopCP_words" + Deadline_StopCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Runnable_word : Deadline_Runnable_words)
							{
								/* Loop through each word in Deadline_StopCP_word */
								for (String Deadline_StopCP_word : Deadline_StopCP_words) 
								{
                            	/* Check if there is a match between Deadline_Runnable_word and Deadline_StopCP_word */
                                if (Deadline_Runnable_word.equals(Deadline_StopCP_word))
                                {
                                	/* Add the matching word to the commonWords set */
                                    commonWord.add(Deadline_Runnable_word);
                                    
                                }
                            }
                        }
						/* Add the short name of the Deadline Stop checkpoint reference to the Deadline_StopCP_Ref_List */
						Deadline_StopCP_Ref_List.add(Deadline_StopCheckPoint.getTargetShortName());
					}
                    if ((commonWords.size() >= 2) && (commonWord.size() >= 2)) 
                    {
                    	/*Add the short name of the Deadline Supervision to the Deadline_Runnable_List*/
                    	Deadline_Runnable_List.add(DeadlineSupervision.getShortName());
                    	
                    } 
                    else 
                    {
                        /*Deadline Start and Stop Checkpoint reference is configured incorrectly.*/
                    }

			     }
			  }
			}
		}
		/* Check alivesupervision_size should be non-zero and deadlinesupervision_size should be zero*/
		else if ((alivesupervision_size != 0) && (deadlinesupervision_size ==0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				String mode = wdgm_mode.getShortName();
				if(!(mode.equals("Initial")))
				{
					/*Iterating over each Alive Supervision in the current WdgMMode*/
					for (WdgMAliveSupervision AliveSupervision:wdgm_mode.getWdgMAliveSupervisions())
					{
						/*Split the alive supervision into individual words */
						List<String> Alive_Runnable_words = wordByWordSplit(AliveSupervision.getShortName());
						log.info("Alive_Runnable_words"+ Alive_Runnable_words);
						/* Initialize sets to store common words between Alive Supervision and Alive CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
						for (IReferenceParameter AliveCheckPoint : AliveSupervision.getWdgMAliveSupervisionCheckpointRefs()) 
						{
							/*Split the alive checkpoint reference into individual words */
							List<String> Alive_CP_words = wordByWordSplit(AliveCheckPoint.getTargetShortName());
							log.info("Alive_CP_words" + Alive_CP_words);
							/* Loop through each word in Alive_Runnable_word */
							for (String Alive_Runnable_word : Alive_Runnable_words)
							{
								/* Loop through each word in Alive_StartCP_word */
								for (String Alive_StartCP_word : Alive_CP_words) 
								{
									/* Check if there is a match between Alive_Runnable_words and Alive_StartCP_word */
									if (Alive_Runnable_word.equals(Alive_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Alive_Runnable_word);
									}
								}
							}
							/* Add the short name of the Alive checkpoint reference to the Alive_CP_Ref_List */
							Alive_CP_Ref_List.add(AliveCheckPoint.getTargetShortName());
						}
		             
						if (commonWords.size() >= 2)  
						{
							/*Add the short name of the Alive Supervision to the Alive_Runnable_List*/
							Alive_Runnable_List.add(AliveSupervision.getShortName());  
						} 
						else 
						{
							/*Alive Checkpoint reference is configured incorrectly.*/
						}
					}
				}
			}
		}
		/* Check both the alivesupervision_size and deadlinesupervision_size should be zero*/
		else
		{
			/* Runnable is not configured hence no code is generated for Monitoring !!!! */
		}
		/*Print the list of deadline runnables*/
		log.info("Deadline_Runnable_List : " +Deadline_Runnable_List);
		/*Print the list of deadline start checkpoint reference */
		log.info("Deadline_StartCP_Ref_List : " +Deadline_StartCP_Ref_List);
		/*Print the list of deadline stop checkpoint reference */
		log.info("Deadline_StopCP_Ref_List : " +Deadline_StopCP_Ref_List);
		
		/*Print the list of alive runnables*/
		log.info("Alive_Runnable_List : " +Alive_Runnable_List);
		/*Print the list of alive checkpoint list*/
		log.info("Alive_CP_List : " +Alive_CP_Ref_List);
		
		/*Iterate over each element in Deadline_Runnable_List*/
		for (String DeadlineSupervision_Details : Deadline_Runnable_List) 
		{
		   /* check whether alive runnable list is present in deadline runnable list or not. */
           if (Alive_Runnable_List.contains(DeadlineSupervision_Details))
           {
        	   /*If the element is present in Alive_Runnable_List, add it to Runnable_CommonElements_List*/
        	   Runnable_CommonElements_List.add(DeadlineSupervision_Details);  
           } 
           else 
           {
        	   /*If the element is not present in Alive_Runnable_List, add it to Runnable_DifferentElements_List*/
        	   Runnable_DifferentElements_List.add(DeadlineSupervision_Details);
                
           }
        }
		/*Iterate over each element in Alive_Runnable_List*/
        for (String  Aliveupervision_Details: Alive_Runnable_List)
        {
        	/* check whether deadline runnable list is not present in alive runnable list or not. */
            if (!Deadline_Runnable_List.contains(Aliveupervision_Details)) 
            {
            	/*If the element is not present in Deadline_Runnable_List, add it to Runnable_DifferentElements_List*/
                Runnable_DifferentElements_List.add(Aliveupervision_Details);
            }   
        }
        /* Add all the common runnable elements to runnable list*/
		Runnable_List.addAll(Runnable_CommonElements_List);
		/* Add all the different runnable elements to runnable list*/
		Runnable_List.addAll(Runnable_DifferentElements_List);
		/*Print the runnable list*/
		log.info("Runnable_List : " +Runnable_List);
		
		/* Check both the alivesupervision_size and deadlinesupervision_size should be non-zero*/
		if((alivesupervision_ini_size != 0) && (deadlinesupervision_ini_size !=0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				String mode = wdgm_mode.getShortName();
				if(mode.equals("Initial"))
				{
					/*Iterating over each Deadline Supervision in the current WdgMMode*/
					for (WdgMDeadlineSupervision Deadline_Ini_Supervision:wdgm_mode.getWdgMDeadlineSupervisions())
					{
						/*Split the deadline supervision into individual words */
						List<String> Deadline_Ini_Runnable_words = wordByWordSplit(Deadline_Ini_Supervision.getShortName());
						log.info("Deadline_Ini_Runnable_words"+ Deadline_Ini_Runnable_words);
                    
						/* Initialize sets to store common words between Deadline Supervision and Deadline Start CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Initialize sets to store common words between Deadline Supervision and Deadline Stop CP reference */
						Set<String> commonWord = new HashSet<>();
                    
						/* Loop through each IReferenceParameter in WdgMDeadlineStartRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_Ini_StartCheckPoint : Deadline_Ini_Supervision.getWdgMDeadlineStartRefs())
						{
							/*Split the deadline start checkpoint reference into individual words */
							List<String> Deadline_Ini_StartCP_words = wordByWordSplit(Deadline_Ini_StartCheckPoint.getTargetShortName());
							log.info("Deadline_Ini_StartCP_words" + Deadline_Ini_StartCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Ini_Runnable_word : Deadline_Ini_Runnable_words)
							{
								/* Loop through each word in Deadline_StartCP_word */
								for (String Deadline_Ini_StartCP_word : Deadline_Ini_StartCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StartCP_word */
									if (Deadline_Ini_Runnable_word.equals(Deadline_Ini_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Deadline_Ini_Runnable_word);
									}
								}
							}
							/* Add the short name of the Deadline start checkpoint reference to the Deadline_StartCP_Ref_List */
							Deadline_Ini_StartCP_Ref_List.add(Deadline_Ini_StartCheckPoint.getTargetShortName());
						}
						/* Loop through each IReferenceParameter in WdgMDeadlineStopRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_Ini_StopCheckPoint : Deadline_Ini_Supervision.getWdgMDeadlineStopRefs())
						{
							/*Split the deadline stop checkpoint reference into individual words */
							List<String> Deadline_Ini_StopCP_words = wordByWordSplit(Deadline_Ini_StopCheckPoint.getTargetShortName());
							log.info("Deadline_Ini_StopCP_words" + Deadline_Ini_StopCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Ini_Runnable_word : Deadline_Ini_Runnable_words)
							{
								/* Loop through each word in Deadline_StopCP_word */
								for (String Deadline_Ini_StopCP_word : Deadline_Ini_StopCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StopCP_word */
									if (Deadline_Ini_Runnable_word.equals(Deadline_Ini_StopCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWord.add(Deadline_Ini_Runnable_word);
									}
								}
							}
							/* Add the short name of the Deadline stop checkpoint reference to the Deadline_StopCP_Ref_List */
							Deadline_Ini_StopCP_Ref_List.add(Deadline_Ini_StopCheckPoint.getTargetShortName());
						}
					
						if ((commonWords.size() >= 2) && (commonWord.size() >= 2)) 
						{
							/*Add the short name of the Deadline Supervision to the Deadline_Runnable_List*/
							Deadline_Ini_Runnable_List.add(Deadline_Ini_Supervision.getShortName());
                    	
						} 
						else 
						{
							/*Deadline Start and Stop Checkpoint reference is configured incorrectly.*/
						}

					}
			
					/*Iterating over each Alive Supervision in the current WdgMMode*/
					for (WdgMAliveSupervision Alive_Ini_Supervision:wdgm_mode.getWdgMAliveSupervisions())
					{
						/*Split the alive supervision into individual words */
						List<String> Alive_Ini_Runnable_words = wordByWordSplit(Alive_Ini_Supervision.getShortName());
						log.info("Alive_Ini_Runnable_words"+ Alive_Ini_Runnable_words);
						/* Initialize sets to store common words between Alive Supervision and Alive CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
						for (IReferenceParameter Alive_Ini_CheckPoint : Alive_Ini_Supervision.getWdgMAliveSupervisionCheckpointRefs()) 
						{
							/*Split the alive checkpoint reference into individual words */
							List<String> Alive_Ini_CP_words = wordByWordSplit(Alive_Ini_CheckPoint.getTargetShortName());
							log.info("Alive_Ini_CP_words" + Alive_Ini_CP_words);
							/* Loop through each word in Alive_Runnable_word */
							for (String Alive_Ini_Runnable_word : Alive_Ini_Runnable_words)
							{
								/* Loop through each word in Alive_StartCP_word */
								for (String Alive_Ini_StartCP_word : Alive_Ini_CP_words) 
								{
									/* Check if there is a match between Alive_Runnable_words and Alive_StartCP_word */
									if (Alive_Ini_Runnable_word.equals(Alive_Ini_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Alive_Ini_Runnable_word);
		                          
									}
								}
							}
							/* Add the short name of the Alive checkpoint reference to the Alive_CP_Ref_List */
							Alive_Ini_CP_Ref_List.add(Alive_Ini_CheckPoint.getTargetShortName());
						}
		             
						if (commonWords.size() >= 2)  
						{
							/*Add the short name of the Alive Supervision to the Alive_Runnable_List*/
							Alive_Ini_Runnable_List.add(Alive_Ini_Supervision.getShortName());  
						} 
						else 
						{
							/*Alive Checkpoint reference is configured incorrectly.*/
						}
					}
				}
			}
		}
		/* Check alivesupervision_size should be zero and deadlinesupervision_size should be non-zero*/
		else if ((alivesupervision_ini_size == 0) && (deadlinesupervision_ini_size !=0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				String mode = wdgm_mode.getShortName();
				if(mode.equals("Initial"))
				{
					/*Iterating over each Deadline Supervision in the current WdgMMode*/
					for (WdgMDeadlineSupervision Deadline_Ini_Supervision:wdgm_mode.getWdgMDeadlineSupervisions())
					{
						/*Split the deadline supervision into individual words */
						List<String> Deadline_Ini_Runnable_words = wordByWordSplit(Deadline_Ini_Supervision.getShortName());
						log.info("Deadline_Ini_Runnable_words"+ Deadline_Ini_Runnable_words);
                    
						/* Initialize sets to store common words between Deadline Supervision and Deadline Start CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Initialize sets to store common words between Deadline Supervision and Deadline Stop CP reference */
						Set<String> commonWord = new HashSet<>();
                    
						/* Loop through each IReferenceParameter in WdgMDeadlineStartRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_Ini_StartCheckPoint : Deadline_Ini_Supervision.getWdgMDeadlineStartRefs())
						{
							/*Split the deadline start checkpoint reference into individual words */
							List<String> Deadline_Ini_StartCP_words = wordByWordSplit(Deadline_Ini_StartCheckPoint.getTargetShortName());
							log.info("Deadline_Ini_StartCP_words" + Deadline_Ini_StartCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Ini_Runnable_word : Deadline_Ini_Runnable_words)
							{
								/* Loop through each word in Deadline_StartCP_word */
								for (String Deadline_Ini_StartCP_word : Deadline_Ini_StartCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StartCP_word */
									if (Deadline_Ini_Runnable_word.equals(Deadline_Ini_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Deadline_Ini_Runnable_word);
                                    
									}
								}
							}
							/* Add the short name of the Deadline Start checkpoint reference to the Deadline_StartCP_Ref_List */
							Deadline_Ini_StartCP_Ref_List.add(Deadline_Ini_StartCheckPoint.getTargetShortName());
						}
						/* Loop through each IReferenceParameter in WdgMDeadlineStopRefs of the current Deadline Supervision */
						for (IReferenceParameter Deadline_Ini_StopCheckPoint : Deadline_Ini_Supervision.getWdgMDeadlineStopRefs())
						{
							/*Split the deadline stop checkpoint reference into individual words */
							List<String> Deadline_Ini_StopCP_words = wordByWordSplit(Deadline_Ini_StopCheckPoint.getTargetShortName());
							log.info("Deadline_Ini_StopCP_words" + Deadline_Ini_StopCP_words);
                        
							/* Loop through each word in Deadline_Runnable_words */
							for (String Deadline_Ini_Runnable_word : Deadline_Ini_Runnable_words)
							{
								/* Loop through each word in Deadline_StopCP_word */
								for (String Deadline_Ini_StopCP_word : Deadline_Ini_StopCP_words) 
								{
									/* Check if there is a match between Deadline_Runnable_word and Deadline_StopCP_word */
									if (Deadline_Ini_Runnable_word.equals(Deadline_Ini_StopCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWord.add(Deadline_Ini_Runnable_word);
                                    
									}
								}
							}
							/* Add the short name of the Deadline Stop checkpoint reference to the Deadline_StopCP_Ref_List */
							Deadline_Ini_StopCP_Ref_List.add(Deadline_Ini_StopCheckPoint.getTargetShortName());
						}
						if ((commonWords.size() >= 2) && (commonWord.size() >= 2)) 
						{
							/*Add the short name of the Deadline Supervision to the Deadline_Runnable_List*/
							Deadline_Ini_Runnable_List.add(Deadline_Ini_Supervision.getShortName());
                    	
						} 
						else 
						{
							/*Deadline Start and Stop Checkpoint reference is configured incorrectly.*/
						}

					}
				}
			}
		}
		/* Check alivesupervision_size should be non-zero and deadlinesupervision_size should be zero*/
		else if ((alivesupervision_ini_size != 0) && (deadlinesupervision_ini_size ==0))
		{
			/*Iterating over each WdgMMode in wdgm_modes*/
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				String mode = wdgm_mode.getShortName();
				if(mode.equals("Initial"))
				{
					/*Iterating over each Alive Supervision in the current WdgMMode*/
					for (WdgMAliveSupervision Alive_Ini_Supervision:wdgm_mode.getWdgMAliveSupervisions())
					{
						/*Split the alive supervision into individual words */
						List<String> Alive_Ini_Runnable_words = wordByWordSplit(Alive_Ini_Supervision.getShortName());
						log.info("Alive_Ini_Runnable_words"+ Alive_Ini_Runnable_words);
						/* Initialize sets to store common words between Alive Supervision and Alive CP reference  */
						Set<String> commonWords = new HashSet<>();
						/* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
						for (IReferenceParameter Alive_Ini_CheckPoint : Alive_Ini_Supervision.getWdgMAliveSupervisionCheckpointRefs()) 
						{
							/*Split the alive checkpoint reference into individual words */
							List<String> Alive_Ini_CP_words = wordByWordSplit(Alive_Ini_CheckPoint.getTargetShortName());
							log.info("Alive_Ini_CP_words" + Alive_Ini_CP_words);
							/* Loop through each word in Alive_Runnable_word */
							for (String Alive_Ini_Runnable_word : Alive_Ini_Runnable_words)
							{
								/* Loop through each word in Alive_StartCP_word */
								for (String Alive_Ini_StartCP_word : Alive_Ini_CP_words) 
								{
									/* Check if there is a match between Alive_Runnable_words and Alive_StartCP_word */
									if (Alive_Ini_Runnable_word.equals(Alive_Ini_StartCP_word))
									{
										/* Add the matching word to the commonWords set */
										commonWords.add(Alive_Ini_Runnable_word);
									}
								}
							}
							/* Add the short name of the Alive checkpoint reference to the Alive_CP_Ref_List */
							Alive_Ini_CP_Ref_List.add(Alive_Ini_CheckPoint.getTargetShortName());
						}
		             
						if (commonWords.size() >= 2)  
						{
							/*Add the short name of the Alive Supervision to the Alive_Runnable_List*/
							Alive_Ini_Runnable_List.add(Alive_Ini_Supervision.getShortName());  
						} 
						else 
						{
							/*Alive Checkpoint reference is configured incorrectly.*/
						}
					}
				}
			}
		}
		/* Check both the alivesupervision_size and deadlinesupervision_size should be zero*/
		else
		{
			/* Runnable is not configured hence no code is generated for Monitoring !!!! */
		}
		/*Print the list of deadline runnables*/
		log.info("Deadline_Ini_Runnable_List : " +Deadline_Ini_Runnable_List);
		/*Print the list of deadline start checkpoint reference */
		log.info("Deadline_Ini_StartCP_Ref_List : " +Deadline_Ini_StartCP_Ref_List);
		/*Print the list of deadline stop checkpoint reference */
		log.info("Deadline_Ini_StopCP_Ref_List : " +Deadline_Ini_StopCP_Ref_List);
		
		/*Print the list of alive runnables*/
		log.info("Alive_Ini_Runnable_List : " +Alive_Ini_Runnable_List);
		/*Print the list of alive checkpoint list*/
		log.info("Alive_Ini_CP_List : " +Alive_Ini_CP_Ref_List);
		
		/*Iterate over each element in Deadline_Runnable_List*/
		for (String Deadline_Ini_Supervision_Details : Deadline_Ini_Runnable_List) 
		{
		   /* check whether alive runnable list is present in deadline runnable list or not. */
           if (Alive_Ini_Runnable_List.contains(Deadline_Ini_Supervision_Details))
           {
        	   /*If the element is present in Alive_Runnable_List, add it to Runnable_CommonElements_List*/
        	   Runnable_Ini_CommonElements_List.add(Deadline_Ini_Supervision_Details);  
           } 
           else 
           {
        	   /*If the element is not present in Alive_Runnable_List, add it to Runnable_DifferentElements_List*/
        	   Runnable_Ini_DifferentElements_List.add(Deadline_Ini_Supervision_Details);
                
           }
        }
		/*Iterate over each element in Alive_Runnable_List*/
        for (String  Alive_Ini_Supervision_Details: Alive_Ini_Runnable_List)
        {
        	/* check whether deadline runnable list is not present in alive runnable list or not. */
            if (!Deadline_Ini_Runnable_List.contains(Alive_Ini_Supervision_Details)) 
            {
            	/*If the element is not present in Deadline_Runnable_List, add it to Runnable_DifferentElements_List*/
                Runnable_Ini_DifferentElements_List.add(Alive_Ini_Supervision_Details);
            }   
        }
        /* Add all the common runnable elements to runnable list*/
		Runnable_Ini_List.addAll(Runnable_Ini_CommonElements_List);
		/* Add all the different runnable elements to runnable list*/
		Runnable_Ini_List.addAll(Runnable_Ini_DifferentElements_List);
		/*Print the runnable list*/
		log.info("Runnable_Ini_List : " +Runnable_Ini_List);
		
		
		/*Iterate over each element in Supervised entity*/
		for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys()) 
		{
			/*Iterate over each element in Checkpoints*/
			for(WdgMCheckpoint checkpoint : supervisedEntity.getWdgMCheckpoints())
			{
				/*Get all the checkpoints and store it checkpoints list*/
				Checkpoints_List.add(checkpoint.getShortName());	
			}
			/*Get all the supervised entity and store it supervised entity list*/
			Supervised_Entity_List.add(supervisedEntity.getShortName());
		}

		/*Print the all the available checkpoints*/
		log.info("Checkpoints_List : " +Checkpoints_List);
		/*Print the all the available Supervised Entity*/
		log.info("Supervised_Entity:"+Supervised_Entity_List);
		

	    /* Iterate over each element in the Checkpoints list*/
		for (String Checkpoints_NameCheck : Checkpoints_List)
		{
		    if (Checkpoints_NameCheck.endsWith("_Strt")) 
		    {
		    	/* If the checkpoint name ends with "_Strt",then the checkpoint name add it to Checkpoints_startList*/
		    	Checkpoints_startList.add(Checkpoints_NameCheck);
		    } 
		    else if (Checkpoints_NameCheck.endsWith("_End")) 
		    {
		    	/* If the checkpoint name ends with "_End",then the checkpoint name add it to Checkpoints_startList*/
		    	Checkpoints_endList.add(Checkpoints_NameCheck);
		    }
		}
		/*If the checkpoint name contain "Strt" then store it in checkpoints start list*/
		log.info("Checkpoints_startList : " +Checkpoints_startList);
		/*If the checkpoint name contain "End" then store it in checkpoints end list*/
		log.info("Checkpoints_endList : " +Checkpoints_endList);
		
		/* Iterate over each element in the Deadline StartCP Reference list*/
        for(String Deadline_StartCP_Ref : Deadline_StartCP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints start list*/
        	for(String Checkpoints_start : Checkpoints_startList)
        	{
        		 /* Check if there is a match between Checkpoints_start and Deadline_StartCP_Ref */
        		if(Checkpoints_start.equals(Deadline_StartCP_Ref))
        		{
        			/*Get the deadline start checkpoint details and store it Deadline StartCP list*/
        			Deadline_StartCP_List.add(Checkpoints_start);
        		}
        	}
        }
        /*Print the all the available Deadline StartCP*/
        log.info("Deadline_StartCP_List" + Deadline_StartCP_List);
        
        /* Iterate over each element in the Deadline StopCP Reference list*/
        for(String Deadline_StopCP_Ref : Deadline_StopCP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints end list*/
        	for(String Checkpoints_end : Checkpoints_endList)
        	{
        		/* Check if there is a match between Checkpoints_end and Deadline_StopCP_Ref */
        		if(Checkpoints_end.equals(Deadline_StopCP_Ref))
        		{
        			/*Get the deadline stop checkpoint details and store it Deadline Stop CP list*/
        			Deadline_StopCP_List.add(Checkpoints_end);
        		}
        	}
        }
        /*Print the all the available Deadline StopCP*/
        log.info("Deadline_StopCP_List" + Deadline_StopCP_List);
        
        int Deadline_StopCP_Count = Deadline_StopCP_List.size();                                  /* Get the size of the deadline Stop CP */
        /*Print the count details of Deadline StopCP*/
        log.info("Deadline_StopCP_Count" +Deadline_StopCP_Count);
        for (int i = 0; i < Deadline_StopCP_Count - 1; i++) 
		{
        	/* The current index as the minimum index */
            int minIndex = i;
            for (int j = i + 1; j < Deadline_StopCP_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (Deadline_StopCP_List.get(j).compareTo(Deadline_StopCP_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/*Swap the elements */
                String temp = Deadline_StopCP_List.get(i);
                Deadline_StopCP_List.set(i, Deadline_StopCP_List.get(minIndex));
                Deadline_StopCP_List.set(minIndex, temp);
            }
        }
        /*Create a new ArrayList to store the deadline stop checkpoint names*/
        List<String> Deadline_StopCP_Sorted_List = new ArrayList<>(Deadline_StopCP_List);
        /*Store the sorted Deadline Stop CP List in the dataModel */
        dataModel.put("Deadline_StopCP_Sorted_List",Deadline_StopCP_Sorted_List);
        /*Print the Deadline StopCP Sorted List*/
		log.info("Deadline_StopCP_Sorted_List:" +Deadline_StopCP_Sorted_List);
		
		/* Iterate over each element in the Alive CP Reference list*/
        for(String Alive_CP_Ref : Alive_CP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints start list*/
        	for(String Checkpoints_start : Checkpoints_startList)
        	{
        		/* Check if there is a match between Checkpoints_start and Alive_CP_Ref */
        		if(Checkpoints_start.equals(Alive_CP_Ref))
        		{
        			/*Get the Checkpoint Start Details*/
        			Alive_CP_List.add(Checkpoints_start);
        		}
        	}
        }
        /*Print the Alive CP list*/
        log.info("Alive_CP_List" + Alive_CP_List);
 
        /* Iterate over each element in the Alive CP list*/
		for (String Alive_CP : Alive_CP_List) 
		{
		   /* Check if there is a match between Deadline_StartCP_List and Alive_CP */
           if (Deadline_StartCP_List.contains(Alive_CP))
           {
        	   /*Get the checkpoint common elements for Deadline and Alive Supervision*/
        	   Checkpoint_CommonElements_List.add(Alive_CP);  
           } 
           else 
           {
        	   /*Get the checkpoint different elements for Deadline and Alive Supervision*/
        	   Checkpoint_DifferentElements_List.add(Alive_CP);
                
           }
        }
		/* Iterate over each element in the Deadline Start CP list*/
        for (String  Deadline_StartCP: Deadline_StartCP_List)
        {
        	/* Check if the element 'Deadline_StartCP' is not present in the 'Alive_CP_List'*/
            if (!Alive_CP_List.contains(Deadline_StartCP)) 
            {	
            	/*Get the checkpoint different elements for Deadline and Alive Supervision*/
                Checkpoint_DifferentElements_List.add(Deadline_StartCP);
            }   
        }
        /*Get the checkpoint common elements and store it CP Start list*/
		CP_Start_List.addAll(Checkpoint_CommonElements_List);
		/*Get the checkpoint different elements and store it CP Start list*/
		CP_Start_List.addAll(Checkpoint_DifferentElements_List);
		/*Print the Start Checkpoint list*/
		log.info("CP_Start_List : " +CP_Start_List);
		
		int CP_Start_Count = CP_Start_List.size();									 /* Get the size of the Start Checkpoints */
		for (int i = 0; i < CP_Start_Count - 1; i++) 
		{
			/* The current index as the minimum index*/
            int minIndex = i;
            for (int j = i + 1; j < CP_Start_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (CP_Start_List.get(j).compareTo(CP_Start_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/* Swap the elements */
                String temp = CP_Start_List.get(i);
                CP_Start_List.set(i, CP_Start_List.get(minIndex));
                CP_Start_List.set(minIndex, temp);
            }
        }
		/*Create a new ArrayList to store the sorted checkpoint names*/
		List<String> CP_Sorted_List = new ArrayList<>(CP_Start_List);
		/*Store the sorted CP List in the dataModel */
        dataModel.put("CP_Sorted_List",CP_Sorted_List);
        /*Print the Sorted Checkpoint list*/
		log.info("CP_Sorted_List:" +CP_Sorted_List);
     
		
		/* Iterate over each element in the Start CP list*/
        for (String entity : CP_Start_List) 
        {
            String entityWithoutChkPntStrt = entity.replace("_ChkPnt_Strt", "");
            /* Check if the element 'entityWithoutChkPntStrt' is present in the 'Supervised_Entity_List'*/
            if (Supervised_Entity_List.contains(entityWithoutChkPntStrt))
            {
            	/*Get the Supervised Entity details*/
            	SE_List.add(entityWithoutChkPntStrt);
            }
        }
        /*Print the Supervised Entities list*/
        log.info("SE_List : " +SE_List);
        
        int SE_Count = SE_List.size();																	/* Get the size of the Supervised Entity */
        /*Print the Supervised Entities count*/
        log.info("SE_Count" +SE_Count);
        for (int i = 0; i < SE_Count - 1; i++) 
		{
        	/* The current index as the minimum index*/
            int minIndex = i;
            for (int j = i + 1; j < SE_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (SE_List.get(j).compareTo(SE_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/* Swap the elements */
                String temp = SE_List.get(i);
                SE_List.set(i, SE_List.get(minIndex));
                SE_List.set(minIndex, temp);
            }
        }
        /*Print the Sorted Supervised Entity List*/
        List<String> SE_Sorted_List = new ArrayList<>(SE_List);
        /*Store the sorted SE details in the dataModel */
        dataModel.put("SE_Sorted_List",SE_Sorted_List);
        /*Print the Sorted Supervised Entity*/
		log.info("SE_Sorted_List:" +SE_Sorted_List);
        
		/* Iterate over each element in the Stop CP list*/
        for (String entity : Deadline_StopCP_List) 
        {
            String entityWithoutChkPntEnd = entity.replace("_ChkPnt_End", "");
            /* Check if the element 'entityWithoutChkPntEnd' is present in the 'Supervised_Entity_List'*/
            if (Supervised_Entity_List.contains(entityWithoutChkPntEnd))
            {
            	/*Get the Supervised Entity details*/
            	supervised_Entitys.add(entityWithoutChkPntEnd);
            }
        }
		/*Print the supervised entities*/
		log.info("supervised_Entitys" +supervised_Entitys);
		
		int supervised_Entitys_Count = supervised_Entitys.size();                              /* Get the size of the Supervised Entity */
		/*Print the Supervised Entities count*/
		log.info("supervised_Entitys_Count" +supervised_Entitys_Count);
		for (int i = 0; i < supervised_Entitys_Count - 1; i++) 
		{
			/* The current index as the minimum index*/
            int minIndex = i;
            for (int j = i + 1; j < supervised_Entitys_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (supervised_Entitys.get(j).compareTo(supervised_Entitys.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/* swap the elements */
                String temp = supervised_Entitys.get(i);
                supervised_Entitys.set(i, supervised_Entitys.get(minIndex));
                supervised_Entitys.set(minIndex, temp);
            }
        }
		/*Print the Sorted Supervised Entity List*/
		List<String> SupervisedEntity_Sorted_List = new ArrayList<>(supervised_Entitys);
		/*Store the sorted SE details in the dataModel */
		dataModel.put("SupervisedEntity_Sorted_List",SupervisedEntity_Sorted_List);
		/*Print the Sorted Supervised Entity*/
		log.info("SupervisedEntity_Sorted_List:" +SupervisedEntity_Sorted_List);
		
	
		List<String> Runnable_Sorted_List = new ArrayList<>();                            /* Create an Array list to store sorted Runnable names.*/
		/* Iterate through each element in the SE_List.*/
		for (String SE_Word : SE_List)
        {
			// Iterate through each element in the Runnable_List.
			for (String Runnable_Word : Runnable_List) 
            {
				/* Check if the current Runnable_Word contains the SE_Word.*/
                if (Runnable_Word.contains(SE_Word))
                {
                	Runnable_Sorted_List.add(Runnable_Word);
                    break;
                }
            }
        }
		/*Add the sorted list to a data model*/
        dataModel.put("Runnable_Sorted_List",Runnable_Sorted_List);
        /*Print the Sorted Runnable list*/
		log.info("Runnable_Sorted_List:" +Runnable_Sorted_List);
		
		List<String> Deadline_Sorted_List = new ArrayList<>();								/* Create an Array list to store sorted deadline Runnable names.*/
		/* Iterate through each element in the SupervisedEntity_Sorted_List.*/
		for (String SE_Word : SupervisedEntity_Sorted_List)
        {
			// Iterate through each element in the Deadline_Runnable_List.
            for (String Runnable_Word : Deadline_Runnable_List)
            {
            	/* Check if the current Runnable_Word contains the SE_Word.*/
                if (Runnable_Word.contains(SE_Word))
                {
                	Deadline_Sorted_List.add(Runnable_Word);
                    break;
                }
            }
        }
		/*Add the sorted list to a data model*/
        dataModel.put("Deadline_Sorted_List",Deadline_Sorted_List);
        /*Print the Sorted Deadline Runnable list*/
        log.info("Deadline_Sorted_List:" +Deadline_Sorted_List);
		
		/*Iterate over each element in Supervised entity*/
		for(WdgMSupervisedEntity Ini_supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys()) 
		{
			/*Iterate over each element in Checkpoints*/
			for(WdgMCheckpoint Ini_checkpoint : Ini_supervisedEntity.getWdgMCheckpoints())
			{
				/*Get all the checkpoints and store it checkpoints list*/
				Checkpoints_Ini_List.add(Ini_checkpoint.getShortName());	
			}
			/*Get all the supervised entity and store it supervised entity list*/
			Supervised_Entity_Ini_List.add(Ini_supervisedEntity.getShortName());
		}

		/*Print the all the available checkpoints*/
		log.info("Checkpoints_Ini_List : " +Checkpoints_Ini_List);
		/*Print the all the available Supervised Entity*/
		log.info("Supervised_Entity:"+Supervised_Entity_Ini_List);
		

	    /* Iterate over each element in the Checkpoints list*/
		for (String Checkpoints_Ini_NameCheck : Checkpoints_Ini_List)
		{
		    if (Checkpoints_Ini_NameCheck.endsWith("_Strt")) 
		    {
		    	/* If the checkpoint name ends with "_Strt",then the checkpoint name add it to Checkpoints_startList*/
		    	Checkpoints_Ini_startList.add(Checkpoints_Ini_NameCheck);
		    } 
		    else if (Checkpoints_Ini_NameCheck.endsWith("_End")) 
		    {
		    	/* If the checkpoint name ends with "_End",then the checkpoint name add it to Checkpoints_startList*/
		    	Checkpoints_Ini_endList.add(Checkpoints_Ini_NameCheck);
		    }
		}
		/*If the checkpoint name contain "Strt" then store it in checkpoints start list*/
		log.info("Checkpoints_Ini_startList : " +Checkpoints_Ini_startList);
		/*If the checkpoint name contain "End" then store it in checkpoints end list*/
		log.info("Checkpoints_Ini_endList : " +Checkpoints_Ini_endList);
		
		/* Iterate over each element in the Deadline StartCP Reference list*/
        for(String Deadline_StartCP_Ini_Ref : Deadline_Ini_StartCP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints start list*/
        	for(String Checkpoints_Ini_start : Checkpoints_Ini_startList)
        	{
        		 /* Check if there is a match between Checkpoints_start and Deadline_StartCP_Ref */
        		if(Checkpoints_Ini_start.equals(Deadline_StartCP_Ini_Ref))
        		{
        			/*Get the deadline start checkpoint details and store it Deadline StartCP list*/
        			Deadline_Ini_StartCP_List.add(Checkpoints_Ini_start);
        		}
        	}
        }
        /*Print the all the available Deadline StartCP*/
        log.info("Deadline_Ini_StartCP_List" + Deadline_Ini_StartCP_List);
        
        /* Iterate over each element in the Deadline StopCP Reference list*/
        for(String Deadline_Ini_StopCP_Ref : Deadline_Ini_StopCP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints end list*/
        	for(String Checkpoints_Ini_end : Checkpoints_Ini_endList)
        	{
        		/* Check if there is a match between Checkpoints_end and Deadline_StopCP_Ref */
        		if(Checkpoints_Ini_end.equals(Deadline_Ini_StopCP_Ref))
        		{
        			/*Get the deadline stop checkpoint details and store it Deadline Stop CP list*/
        			Deadline_Ini_StopCP_List.add(Checkpoints_Ini_end);
        		}
        	}
        }
        /*Print the all the available Deadline StopCP*/
        log.info("Deadline_Ini_StopCP_List" + Deadline_Ini_StopCP_List);
        
        int Deadline_Ini_StopCP_Count = Deadline_Ini_StopCP_List.size();                                  /* Get the size of the deadline Stop CP */
        /*Print the count details of Deadline StopCP*/
        log.info("Deadline_Ini_StopCP_Count" +Deadline_Ini_StopCP_Count);
        for (int i = 0; i < Deadline_Ini_StopCP_Count - 1; i++) 
		{
        	/* The current index as the minimum index */
            int minIndex = i;
            for (int j = i + 1; j < Deadline_Ini_StopCP_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (Deadline_Ini_StopCP_List.get(j).compareTo(Deadline_Ini_StopCP_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/*Swap the elements */
                String temp = Deadline_Ini_StopCP_List.get(i);
                Deadline_Ini_StopCP_List.set(i, Deadline_Ini_StopCP_List.get(minIndex));
                Deadline_Ini_StopCP_List.set(minIndex, temp);
            }
        }
        /*Create a new ArrayList to store the deadline stop checkpoint names*/
        List<String> Deadline_Ini_StopCP_Sorted_List = new ArrayList<>(Deadline_Ini_StopCP_List);
        /*Store the sorted Deadline Stop CP List in the dataModel */
        dataModel.put("Deadline_Ini_StopCP_Sorted_List",Deadline_Ini_StopCP_Sorted_List);
        /*Print the Deadline StopCP Sorted List*/
		log.info("Deadline_Ini_StopCP_Sorted_List:" +Deadline_Ini_StopCP_Sorted_List);
		
		/* Iterate over each element in the Alive CP Reference list*/
        for(String Alive_Ini_CP_Ref : Alive_Ini_CP_Ref_List)
        {
        	/* Iterate over each element in the Checkpoints start list*/
        	for(String Checkpoints_Ini_start : Checkpoints_Ini_startList)
        	{
        		/* Check if there is a match between Checkpoints_start and Alive_CP_Ref */
        		if(Checkpoints_Ini_start.equals(Alive_Ini_CP_Ref))
        		{
        			/*Get the Checkpoint Start Details*/
        			Alive_Ini_CP_List.add(Checkpoints_Ini_start);
        		}
        	}
        }
        /*Print the Alive CP list*/
        log.info("Alive_Ini_CP_List" + Alive_Ini_CP_List);
 
        /* Iterate over each element in the Alive CP list*/
		for (String Alive_Ini_CP : Alive_Ini_CP_List) 
		{
		   /* Check if there is a match between Deadline_StartCP_List and Alive_CP */
           if (Deadline_Ini_StartCP_List.contains(Alive_Ini_CP))
           {
        	   /*Get the checkpoint common elements for Deadline and Alive Supervision*/
        	   Checkpoint_Ini_CommonElements_List.add(Alive_Ini_CP);  
           } 
           else 
           {
        	   /*Get the checkpoint different elements for Deadline and Alive Supervision*/
        	   Checkpoint_Ini_DifferentElements_List.add(Alive_Ini_CP);
                
           }
        }
		/* Iterate over each element in the Deadline Start CP list*/
        for (String  Deadline_Ini_StartCP: Deadline_Ini_StartCP_List)
        {
        	/* Check if the element 'Deadline_StartCP' is not present in the 'Alive_CP_List'*/
            if (!Alive_Ini_CP_List.contains(Deadline_Ini_StartCP)) 
            {	
            	/*Get the checkpoint different elements for Deadline and Alive Supervision*/
                Checkpoint_Ini_DifferentElements_List.add(Deadline_Ini_StartCP);
            }   
        }
        /*Get the checkpoint common elements and store it CP Start list*/
		CP_Start_Ini_List.addAll(Checkpoint_Ini_CommonElements_List);
		/*Get the checkpoint different elements and store it CP Start list*/
		CP_Start_Ini_List.addAll(Checkpoint_Ini_DifferentElements_List);
		/*Print the Start Checkpoint list*/
		log.info("CP_Start_List : " +CP_Start_List);
		
		int CP_Ini_Start_Count = CP_Start_Ini_List.size();									 /* Get the size of the Start Checkpoints */
		for (int i = 0; i < CP_Ini_Start_Count - 1; i++) 
		{
			/* The current index as the minimum index*/
            int minIndex = i;
            for (int j = i + 1; j < CP_Ini_Start_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (CP_Start_Ini_List.get(j).compareTo(CP_Start_Ini_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/* Swap the elements */
                String temp = CP_Start_Ini_List.get(i);
                CP_Start_Ini_List.set(i, CP_Start_Ini_List.get(minIndex));
                CP_Start_Ini_List.set(minIndex, temp);
            }
        }
		/*Create a new ArrayList to store the sorted checkpoint names*/
		List<String> CP_Ini_Sorted_List = new ArrayList<>(CP_Start_Ini_List);
		/*Store the sorted CP List in the dataModel */
        dataModel.put("CP_Ini_Sorted_List",CP_Ini_Sorted_List);
        /*Print the Sorted Checkpoint list*/
		log.info("CP_Ini_Sorted_List:" +CP_Ini_Sorted_List);
     
		/* Iterate over each element in the Start CP list*/
        for (String entity_Ini : CP_Start_Ini_List) 
        {
            String entityWithoutChkPntStrt = entity_Ini.replace("_ChkPnt_Strt", "");
            /* Check if the element 'entityWithoutChkPntStrt' is present in the 'Supervised_Entity_List'*/
            if (Supervised_Entity_Ini_List.contains(entityWithoutChkPntStrt))
            {
            	/*Get the Supervised Entity details*/
            	SE_Ini_List.add(entityWithoutChkPntStrt);
            }
        }
        /*Print the Supervised Entities list*/
        log.info("SE_Ini_List : " +SE_Ini_List);
        
        int SE_Ini_Count = SE_Ini_List.size();																	/* Get the size of the Supervised Entity */
        /*Print the Supervised Entities count*/
        log.info("SE_Ini_Count" +SE_Ini_Count);
        for (int i = 0; i < SE_Ini_Count - 1; i++) 
		{
        	/* The current index as the minimum index*/
            int minIndex = i;
            for (int j = i + 1; j < SE_Ini_Count; j++) 
            {
            	/* Compare elements at index j and minIndex */
                if (SE_Ini_List.get(j).compareTo(SE_Ini_List.get(minIndex)) < 0) 
                {
                	/* Update minIndex if the element at j is smaller */
                    minIndex = j;
                }
            }
            /* If the minimum index is not the current index (i), swap the elements */
            if (minIndex != i) 
            {
            	/* Swap the elements */
                String temp = SE_Ini_List.get(i);
                SE_Ini_List.set(i, SE_Ini_List.get(minIndex));
                SE_Ini_List.set(minIndex, temp);
            }
        }
        /*Print the Sorted Supervised Entity List*/
        List<String> SE_Ini_Sorted_List = new ArrayList<>(SE_Ini_List);
        /*Store the sorted SE details in the dataModel */
        dataModel.put("SE_Ini_Sorted_List",SE_Ini_Sorted_List);
        /*Print the Sorted Supervised Entity*/
		log.info("SE_Ini_Sorted_List:" +SE_Ini_Sorted_List);
        
        for (String entity_Ini : Deadline_Ini_StopCP_List) 
        {
            String entityWithoutChkPntStrt = entity_Ini.replace("_ChkPnt_End", "");
            if (Supervised_Entity_Ini_List.contains(entityWithoutChkPntStrt))
            {
            	supervised_Entitys_Ini.add(entityWithoutChkPntStrt);
            }
        }
		/*Print the supervised entities*/
		log.info("supervised_Entitys_Ini" +supervised_Entitys_Ini);
		
		int supervised_Entitys_Ini_Count = supervised_Entitys_Ini.size();
        log.info("supervised_Entitys_Ini_Count" +supervised_Entitys_Ini_Count);
		for (int i = 0; i < supervised_Entitys_Ini_Count - 1; i++) 
		{
            int minIndex = i;
            for (int j = i + 1; j < supervised_Entitys_Ini_Count; j++) 
            {
                if (supervised_Entitys_Ini.get(j).compareTo(supervised_Entitys_Ini.get(minIndex)) < 0) 
                {
                    minIndex = j;
                }
            }
            if (minIndex != i) 
            {
                String temp = supervised_Entitys_Ini.get(i);
                supervised_Entitys_Ini.set(i, supervised_Entitys_Ini.get(minIndex));
                supervised_Entitys_Ini.set(minIndex, temp);
            }
        }
		List<String> SupervisedEntity_Ini_Sorted_List = new ArrayList<>(supervised_Entitys_Ini);
		dataModel.put("SupervisedEntity_Ini_Sorted_List",SupervisedEntity_Ini_Sorted_List);
		log.info("SupervisedEntity_Ini_Sorted_List:" +SupervisedEntity_Ini_Sorted_List);
		
	
		List<String> Runnable_Ini_Sorted_List = new ArrayList<>();
        for (String SE_Ini_Word : SE_Ini_List)
        {
            for (String Runnable_Ini_Word : Runnable_Ini_List)
            {
                if (Runnable_Ini_Word.contains(SE_Ini_Word))
                {
                	Runnable_Ini_Sorted_List.add(Runnable_Ini_Word);
                    break;
                }
            }
        }
        dataModel.put("Runnable_Ini_Sorted_List",Runnable_Ini_Sorted_List);
		log.info("Runnable_Ini_Sorted_List:" +Runnable_Ini_Sorted_List);
		
		List<String> Deadline_Ini_Sorted_List = new ArrayList<>();
        for (String SE_Ini_Word : SupervisedEntity_Ini_Sorted_List)
        {
            for (String Runnable_Ini_Word : Deadline_Ini_Runnable_List)
            {
                if (Runnable_Ini_Word.contains(SE_Ini_Word))
                {
                	Deadline_Ini_Sorted_List.add(Runnable_Ini_Word);
                    break;
                }
            }
        }
        dataModel.put("Deadline_Ini_Sorted_List",Deadline_Ini_Sorted_List);
		log.info("Deadline_Ini_Sorted_List:" +Deadline_Ini_Sorted_List);
		/***********************************************************************************************/
       
		/**********************************************************************************************
        						Internal Graph of Logical Supervision List Details
        ***********************************************************************************************/ 
		log.info("********************************Internal Logical Supervision Started****************************************");
        /*Iterate over each element in Supervised entity*/
		for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys()) 
		{
		    int count = 0;
		    List<String> Int_CP_Init_Ref_List = new ArrayList<>();
		    List<String> Int_CP_Fnl_Ref_List = new ArrayList<>();
		    log.info("SE Entity :"+supervisedEntity.getShortName());
            for (IReferenceParameter Int_CP_Initial_Ref : supervisedEntity.getWdgMInternalCheckpointInitialRefs())
            {
        	   Int_CP_Init_Ref_List.add(Int_CP_Initial_Ref.getTargetShortName());
        	   
            }
            log.info("Int_CP_Init_Ref_List" +Int_CP_Init_Ref_List);
            int Int_CP_Init_Ref_size = Int_CP_Init_Ref_List.size();
            log.info("Int_CP_Init_Ref_size" +Int_CP_Init_Ref_size);
            for (IReferenceParameter Int_CP_Final_Ref : supervisedEntity.getWdgMInternalCheckpointFinalRefs())
            {
                Int_CP_Fnl_Ref_List.add(Int_CP_Final_Ref.getTargetShortName());
            	
            }
            log.info("Int_CP_Fnl_Ref_List" +Int_CP_Fnl_Ref_List);
            int Int_CP_Fnl_Ref_size = Int_CP_Init_Ref_List.size();
            log.info("Int_CP_Fnl_Ref_size" +Int_CP_Fnl_Ref_size);
            String[] Int_CP_Init_Refer = new String[Int_CP_Init_Ref_List.size()];
            String[] Int_CP_Fnl_Refer = new String[Int_CP_Fnl_Ref_List.size()];
           
            for (WdgMInternalTransition Int_Transition : supervisedEntity.getWdgMInternalTransitions())
		    {
			   count++; 
		    }
		    log.info("count: " +count);
          
		    int[] Int_init_done = new int[Int_CP_Init_Ref_List.size()];
		    int[] Int_final_done = new int[Int_CP_Fnl_Ref_List.size()];
         
            for(int i=0; ((i< Int_CP_Init_Ref_size) && (i< Int_CP_Fnl_Ref_size));i++)
            {  
        	  Int_CP_Init_Refer[i] = Int_CP_Init_Ref_List.get(i);
        	  Int_CP_Fnl_Refer[i] = Int_CP_Fnl_Ref_List.get(i);
        	  log.info("Int_CP_Init_Refer:" +Int_CP_Init_Refer[i]);
        	  log.info("Int_CP_Fnl_Refer:" +Int_CP_Fnl_Refer[i]);
              int Int_count = count; 
             
        	  while(Int_count > 0 )  
              {
                for (WdgMInternalTransition Int_Transition : supervisedEntity.getWdgMInternalTransitions())
                {
                  IReferenceParameter Int_Transition_SourceRef = Int_Transition.getWdgMInternalTransitionSourceRef();
                  IReferenceParameter Int_Transition_DestRef = Int_Transition.getWdgMInternalTransitionDestRef();
            	  String Int_Transition_SrcRef = Int_Transition_SourceRef.getTargetShortName();
            	  log.info("Int_Transition_SrcRef:" +Int_Transition_SrcRef);
                  String Int_Transition_DstRef = Int_Transition_DestRef.getTargetShortName();
            	  log.info("Int_Transition_DstRef:" +Int_Transition_DstRef);
            			
            	  if((Int_CP_Init_Refer[i].equals(Int_Transition_SrcRef)) && (Int_init_done[i] == 0))
                  {
            		Int_init_done[i]++;
            		String Int_Transition_Details = Int_Transition.getShortName();
                    String CP_Ref = Int_Transition_SrcRef;
                	String SP_Ref = supervisedEntity.getShortName();
                	log.info("Int_Transition_Details : " +Int_Transition_Details);
                	log.info("CP_Ref : " +CP_Ref);
                	log.info("SP_Ref : " +SP_Ref);
                	Dest_CP_Ref = Int_Transition_DstRef;
                	log.info("Dest_CP_Ref : " +Dest_CP_Ref);
                	Int_count--;  
                	log.info("Int_count : " +Int_count);
                	Int_Transition_StartPt_List.add(Int_Transition_Details);
                	Int_Transition_CPStrt_List.add(CP_Ref);
                	Int_Transition_SEStrt_List.add(SP_Ref);
                	if((Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i])) && (Int_final_done[i] == 0))
                 	{
                		Int_final_done[i]++;
                 		String Int_Transition_Details1 = Int_Transition.getShortName();
                 		String CP_Ref1 = Dest_CP_Ref;
                 		String SP_Ref1 = supervisedEntity.getShortName();
                 		log.info("Int_Transition_Details : " +Int_Transition_Details1);
                 		log.info("CP_Ref : " +CP_Ref1);
                 		log.info("SP_Ref : " +SP_Ref1);
                 		Int_count--;
                 		log.info("Int_count : " +Int_count);
                 		Int_Transition_EndPt_List.add(Int_Transition_Details1);
                 		Int_Transition_CPEnd_List.add(CP_Ref1);
                    	Int_Transition_SEEnd_List.add(SP_Ref1);
                 	}
                	else
                	{
                		log.info("Destination Checkpoint reference is different from Internal transition Final Checkpoint");
                	}
            				 
            	  }
            	  else if(Dest_CP_Ref.equals(Int_Transition_SrcRef))
            	  {
            	    	String Int_Transition_Details = Int_Transition.getShortName();
            		    String CP_Ref = Dest_CP_Ref;
            		    String SP_Ref = supervisedEntity.getShortName();
            		    log.info("Int_Transition_Details : " +Int_Transition_Details);
            		    log.info("CP_Ref : " +CP_Ref);
            		    log.info("SP_Ref : " +SP_Ref);
            		    Dest_CP_Ref = Int_Transition_DstRef;
            		    log.info("Dest_CP_Ref : " +Dest_CP_Ref);
            		    Int_count--;
            		    log.info("count : " +Int_count);
            		    Int_Transition_StartPt_List.add(Int_Transition_Details);
            		    Int_Transition_CPStrt_List.add(CP_Ref);
                	    Int_Transition_SEStrt_List.add(SP_Ref);
            	  }
            	  else if(Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i]))
            	  {
            		  Int_count--;
            		  log.info("count : " +Int_count);
            	  }
            	  else
            	  {
            		  log.info("Destination Checkpoint reference is different from Internal transition Initial,Final and Source Checkpoint");
            	  }
            			     
            	  if((Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i])) && (Int_final_done[i] == 0))
            	  {
            		  Int_final_done[i]++;
            		  String Int_Transition_Details2 = Int_Transition.getShortName();
            		  Int_Transition_EndPt_List.add(Int_Transition_Details2);
              		  log.info("Int_Transition_Details2 : " +Int_Transition_Details2);
              		  String CP_Ref = Dest_CP_Ref;
            		  String SP_Ref = supervisedEntity.getShortName();
            		  log.info("Int_Transition_Details2 : " +Int_Transition_Details2);
            		  log.info("CP_Ref : " +CP_Ref);
            		  log.info("SP_Ref : " +SP_Ref);
              		  Int_Transition_CPEnd_List.add(CP_Ref);
                	  Int_Transition_SEEnd_List.add(SP_Ref);
            	  }
                }
                dataModel.put("Int_Transition_StartPt_List",Int_Transition_StartPt_List);
                log.info("Int_Transition_StartPt_List : " +Int_Transition_StartPt_List);
                dataModel.put("Int_Transition_EndPt_List",Int_Transition_EndPt_List);
                log.info("Int_Transition_EndPt_List : " +Int_Transition_EndPt_List);
                dataModel.put("Int_Transition_CPStrt_List",Int_Transition_CPStrt_List);
                log.info("Int_Transition_CPStrt_List : " +Int_Transition_CPStrt_List);
                dataModel.put("Int_Transition_SEStrt_List",Int_Transition_SEStrt_List);
                log.info("Int_Transition_SEStrt_List : " +Int_Transition_SEStrt_List);
                dataModel.put("Int_Transition_CPEnd_List",Int_Transition_CPEnd_List);
                log.info("Int_Transition_CPEnd_List : " +Int_Transition_CPEnd_List);
                dataModel.put("Int_Transition_SEEnd_List",Int_Transition_SEEnd_List);
                log.info("Int_Transition_SEEnd_List : " +Int_Transition_SEEnd_List);
                log.info("*****************Next Internal Graph Supervision Iteration Started************************");
             }
             Int_Transition_Final_StrtPt.addAll(Int_Transition_StartPt_List);
             Int_Transition_Final_EndPt.addAll(Int_Transition_EndPt_List);
             Int_Transition_Final_CPStrt.addAll(Int_Transition_CPStrt_List);
             Int_Transition_Final_SEStrt.addAll(Int_Transition_SEStrt_List);
             Int_Transition_Final_CPEnd.addAll(Int_Transition_CPEnd_List);
             Int_Transition_Final_SEEnd.addAll(Int_Transition_SEEnd_List);
             Int_Transition_EndPt_List.clear();
             Int_Transition_StartPt_List.clear();
             Int_Transition_CPStrt_List.clear();
             Int_Transition_SEStrt_List.clear();
             Int_Transition_CPEnd_List.clear();
             Int_Transition_SEEnd_List.clear();
            }
		}
       dataModel.put("Int_Transition_Final_StrtPt",Int_Transition_Final_StrtPt);
       log.info("Int_Transition_Final_StrtPt : " +Int_Transition_Final_StrtPt);
       dataModel.put("Int_Transition_Final_EndPt",Int_Transition_Final_EndPt);
       log.info("Int_Transition_Final_EndPt : " +Int_Transition_Final_EndPt);
       dataModel.put("Int_Transition_Final_CPStrt",Int_Transition_Final_CPStrt);
       log.info("Int_Transition_Final_CPStrt : " +Int_Transition_Final_CPStrt);
       dataModel.put("Int_Transition_Final_SEStrt",Int_Transition_Final_SEStrt);
       log.info("Int_Transition_Final_SEStrt : " +Int_Transition_Final_SEStrt);
       dataModel.put("Int_Transition_Final_CPEnd",Int_Transition_Final_CPEnd);
       log.info("Int_Transition_Final_CPEnd : " +Int_Transition_Final_CPEnd);
       dataModel.put("Int_Transition_Final_SEEnd",Int_Transition_Final_SEEnd);
       log.info("Int_Transition_Final_SEEnd : " +Int_Transition_Final_SEEnd);
       
       /***********************************************************************************************/
       
       /**********************************************************************************************
							External Graph of Logical Supervision List Details
       ***********************************************************************************************/  
       
       if((external_logicalsupervision_size != 0))
       {
    	  log.info("********************************External Logical Supervision Started****************************************");
		  for (WdgMMode  wdgm_mode : wdgm_modes ) 
		  {
			 for (WdgMExternalLogicalSupervision ExternalLogicalSupervision:wdgm_mode.getWdgMExternalLogicalSupervisions())
			 { 
				int count = 0;
				List<String> Ext_CP_Init_Ref_List = new ArrayList<>();
				List<String> Ext_CP_Fnl_Ref_List = new ArrayList<>();
			    for(IReferenceParameter Ext_CP_Initial_Ref:ExternalLogicalSupervision.getWdgMExternalCheckpointInitialRefs())
			    { 
				   Ext_CP_Init_Ref_List.add(Ext_CP_Initial_Ref.getTargetShortName());
		        }
		        log.info("Ext_CP_Init_Ref_List" +Ext_CP_Init_Ref_List);
		        int Ext_CP_Init_Ref_size = Ext_CP_Init_Ref_List.size();
		        
		        for (IReferenceParameter Ext_CP_Final_Ref : ExternalLogicalSupervision.getWdgMExternalCheckpointFinalRefs())
		        {
		           Ext_CP_Fnl_Ref_List.add(Ext_CP_Final_Ref.getTargetShortName());
		        }
		        log.info("Ext_CP_Fnl_Ref_List" +Ext_CP_Fnl_Ref_List);
		        int Ext_CP_Fnl_Ref_size = Ext_CP_Init_Ref_List.size();
		        log.info("Ext_CP_Init_Ref_size" +Ext_CP_Init_Ref_size);
		        log.info("Ext_CP_Fnl_Ref_size" +Ext_CP_Fnl_Ref_size);
		        String[] Ext_CP_Init_Refer = new String[Ext_CP_Init_Ref_List.size()];
		        String[] Ext_CP_Fnl_Refer = new String[Ext_CP_Fnl_Ref_List.size()];
		        for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
			    {
				  count++; 
			    }
			    log.info("count: " +count);
			    int[] Ext_init_done = new int[Ext_CP_Init_Ref_List.size()];
				int[] Ext_final_done = new int[Ext_CP_Fnl_Ref_List.size()];
	         
	            for(int i=0; ((i< Ext_CP_Init_Ref_size) && (i< Ext_CP_Fnl_Ref_size));i++)
	            {  
	        	   Ext_CP_Init_Refer[i] = Ext_CP_Init_Ref_List.get(i);
	        	   Ext_CP_Fnl_Refer[i] = Ext_CP_Fnl_Ref_List.get(i);
	        	   log.info("Ext_CP_Init_Refer:" +Ext_CP_Init_Refer[i]);
	        	   log.info("Ext_CP_Fnl_Refer:" +Ext_CP_Fnl_Refer[i]);
	               int Ext_count = count;
	               
	        	   while(Ext_count > 0)  
	               {
	                  for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
	                  {
	                    IReferenceParameter Ext_Transition_SourceRef = Ext_Transition.getWdgMExternalTransitionSourceRef();
	                    IReferenceParameter Ext_Transition_DestRef = Ext_Transition.getWdgMExternalTransitionDestRef();
	            	    String Ext_Transition_SrcRef = Ext_Transition_SourceRef.getTargetShortName();
	            	    log.info("Ext_Transition_SrcRef:" +Ext_Transition_SrcRef);
	                    String Ext_Transition_DstRef = Ext_Transition_DestRef.getTargetShortName();
	            	    log.info("Ext_Transition_DstRef:" +Ext_Transition_DstRef);
	            			
	            	    if((Ext_CP_Init_Refer[i].equals(Ext_Transition_SrcRef)) && (Ext_init_done[i] == 0))
	                    {
	            	    	Ext_init_done[i]++;
	            		    String Ext_Transition_Details = Ext_Transition.getShortName();
	                        String CP_Ref = Ext_Transition_SrcRef;
	                	    log.info("Ext_Transition_Details : " +Ext_Transition_Details);
	                	    log.info("CP_Ref : " +CP_Ref);
	                	    Dest_CP_Ref = Ext_Transition_DstRef;
	                	    log.info("Dest_CP_Ref : " +Dest_CP_Ref);
	                	    Ext_count--;  
	                	    log.info("Ext_count : " +Ext_count);
	                	    Ext_Transition_StartPt_List.add(Ext_Transition_Details);
	                	    Ext_Transition_CPStrt_List.add(CP_Ref);
	                	    if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
	                 	    {
	                	    	Ext_final_done[i]++;
	                 	    	log.info("Ext_Transition_Details : ");
	                 	    	String Ext_Transition_Details1 = Ext_Transition.getShortName();
	                 	    	String CP_Ref1 = Dest_CP_Ref;
	                 	    	log.info("Ext_Transition_Details : " +Ext_Transition_Details1);
	                 	    	log.info("CP_Ref : " +CP_Ref1);
	                 	    	Ext_count--;
	                 	    	log.info("Ext_count : " +Ext_count);
	                 		    Ext_Transition_EndPt_List.add(Ext_Transition_Details1);
	                 		    Ext_Transition_CPEnd_List.add(CP_Ref1);
	                 	    }
	                	    else
	                	    {
	                		       log.info("Destination Checkpoint reference is different from the External transition Final Checkpoint.");
	                	    }
	            				 
	            	    }
	            	    else if(Dest_CP_Ref.equals(Ext_Transition_SrcRef))
	            	    {
	            		    String Ext_Transition_Details = Ext_Transition.getShortName();
	            		    String CP_Ref = Dest_CP_Ref;
	            		    log.info("Ext_Transition_Details : " +Ext_Transition_Details);
	            		    log.info("CP_Ref : " +CP_Ref);
	            		    Dest_CP_Ref = Ext_Transition_DstRef;
	            		    log.info("Dest_CP_Ref : " +Dest_CP_Ref);
	            		    Ext_count--;
	            		    log.info("Ext_count : " +Ext_count);
	            		    Ext_Transition_StartPt_List.add(Ext_Transition_Details);
	            		    Ext_Transition_CPStrt_List.add(CP_Ref);	
	            	    }
	            	    else if(Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i]))
	            	    {
	            		  Ext_count--;
	            		  log.info("Ext_count : " +Ext_count);
	            	    }
	            	    else
	            	    {
	            		   log.info("Destination Checkpoint reference is different from the External transition Initial,Final and Source Checkpoint.");
	            	    }
	            			     
	            	    if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
	            	    {
	            		    Ext_final_done[i]++;
	            		    String Ext_Transition_Details2 = Ext_Transition.getShortName();
	            		    Ext_Transition_EndPt_List.add(Ext_Transition_Details2);
	              		    log.info("Ext_Transition_Details2 : " +Ext_Transition_Details2);
	              		    String CP_Ref = Dest_CP_Ref;
	            		    log.info("Ext_Transition_Details2 : " +Ext_Transition_Details2);
	            		    log.info("CP_Ref : " +CP_Ref);
	              		    Ext_Transition_CPEnd_List.add(CP_Ref);
	              
	                	
	            	    }
	                }
	                dataModel.put("Ext_Transition_StartPt_List",Ext_Transition_StartPt_List);
	                log.info("Ext_Transition_StartPt_List : " +Ext_Transition_StartPt_List);
	                dataModel.put("Ext_Transition_EndPt_List",Ext_Transition_EndPt_List);
	                log.info("Ext_Transition_EndPt_List : " +Ext_Transition_EndPt_List);
	                dataModel.put("Ext_Transition_CPStrt_List",Ext_Transition_CPStrt_List);
	                log.info("Ext_Transition_CPStrt_List : " +Ext_Transition_CPStrt_List);
	                dataModel.put("Ext_Transition_CPEnd_List",Ext_Transition_CPEnd_List);
	                log.info("Ext_Transition_CPEnd_List : " +Ext_Transition_CPEnd_List);
	                
	            }
	            Ext_Transition_Final_StrtPt.addAll(Ext_Transition_StartPt_List);
	            Ext_Transition_Final_EndPt.addAll(Ext_Transition_EndPt_List);
	            Ext_Transition_Final_CPStrt.addAll(Ext_Transition_CPStrt_List);
	            Ext_Transition_Final_CPEnd.addAll(Ext_Transition_CPEnd_List);
	            Ext_Transition_EndPt_List.clear();
	            Ext_Transition_StartPt_List.clear();
	            Ext_Transition_CPStrt_List.clear();
	            Ext_Transition_CPEnd_List.clear();
	            log.info("*****************Next External Graph Supervision Iteration Started************************");
	        }
		}
	  }	
	  dataModel.put("Ext_Transition_Final_StrtPt",Ext_Transition_Final_StrtPt);
	  log.info("Ext_Transition_Final_StrtPt : " +Ext_Transition_Final_StrtPt);
	  dataModel.put("Ext_Transition_Final_EndPt",Ext_Transition_Final_EndPt);
	  log.info("Ext_Transition_Final_EndPt : " +Ext_Transition_Final_EndPt);
	  dataModel.put("Ext_Transition_Final_CPStrt",Ext_Transition_Final_CPStrt);
	  log.info("Ext_Transition_Final_CPStrt : " +Ext_Transition_Final_CPStrt);
	  dataModel.put("Ext_Transition_Final_CPEnd",Ext_Transition_Final_CPEnd);
	  log.info("Ext_Transition_Final_CPEnd : " +Ext_Transition_Final_CPEnd);
	  
	  for(String Ext_Transition_CPStrt : Ext_Transition_Final_CPStrt)
	  {
		  for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys())
		  {
			  String SP = supervisedEntity.getShortName();
			  if(Ext_Transition_CPStrt.contains(SP))
			  {
				  Ext_Transition_Final_SEStrt.add(SP);
			  }
		  }
	  }
	  for(String Ext_Transition_CPEnd : Ext_Transition_Final_CPEnd)
	  {
		  for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys())
		  {
			  String SP = supervisedEntity.getShortName();
			  if(Ext_Transition_CPEnd.contains(SP))
			  {
				  Ext_Transition_Final_SEEnd.add(SP);
			  }
		  }
	  }
	  dataModel.put("Ext_Transition_Final_SEStrt",Ext_Transition_Final_SEStrt);
	  log.info("Ext_Transition_Final_SEStrt"+Ext_Transition_Final_SEStrt);
	  dataModel.put("Ext_Transition_Final_SEEnd",Ext_Transition_Final_SEEnd);
	  log.info("Ext_Transition_Final_SEEnd"+Ext_Transition_Final_SEEnd);
    }
	/***********************************************************************************************/	
		
		try
		{
			IInputFile inputFile = pContext.getInputFile("rbf_SftyHw_WdgM_Hook_c.ftl");
			IOutputFile outputFile = pContext.getOutputFile("rbf_SftyHw_WdgM_Hook.c");
			inputFile.processAsTemplate(dataModel, outputFile);
		}
		catch(Exception exception) 
		{
			log.error(exception.getMessage());
		}
	}
	
	private List<String> wordByWordSplit(String element) 
    {
        List<String> words = new ArrayList<>();
        StringBuilder word = new StringBuilder();
        for (int i = 0; i < element.length(); i++) 
        {
            char c = element.charAt(i);
            if (c != '_') 
            {
                word.append(c);
            } 
            else
            {
            	
                words.add(word.toString());
                word = new StringBuilder();
            }
        }
        words.add(word.toString()); // Append the last word after the loop
        return words;
    }

	/**********************************************************************************************
	Function Name : generateHeader_rbf_SftyHw_WdgM_Hook_RteCfg_h
	Description   : To generate output file 'rbf_SftyHw_WdgM_Hook.h' by using freemarker template 
				    file rbf_SftyHw_WdgM_Hook_h.ftl as input.
	Parameters    : IContext, EcucValues
	***********************************************************************************************/
	private void generateHeader_rbf_SftyHw_WdgM_Hook_RteCfg_h( IContext pContext, EcucValues ecucValues)
	{
		log.info("[generateHeader_rbf_SftyHw_WdgM_Hook_h] function started");
		Map<String , Object> dataModel = new HashMap<>();
		dataModel.put("YEAR", YEAR);
		
		WdgMGeneral wdgmGeneral = ecucValues.getWdgM().getWdgMGeneral();      							/*Create a new ArrayList to store the WdgM General.*/
		List<String> Deadline_Runnable_List=new ArrayList<String>();                     				/*Create a new ArrayList to store the alive runnables*/
		List<String> Alive_Runnable_List=new ArrayList<String>();                          				/*Create a new ArrayList to store the alive runnables*/
		List<WdgMMode> wdgm_modes=ecucValues.getWdgM().getWdgMConfigSet().getWdgMModes(); 				/*Create a new ArrayList to store the modes.*/
		List<String>  Runnable_CommonElements_List = new  ArrayList<String>();    						/*Create a new ArrayList to store the runnables contain same elements.*/
		List<String>  Runnable_DifferentElements_List = new  ArrayList<String>();  						/*Create a new ArrayList to store the runnables contain different elements.*/
		List<String>  Runnable_List = new  ArrayList<String>();          								/*Create a new ArrayList to store the runnables names.*/
		List<String>  Int_Transition_StartPt_List = new  ArrayList<String>();  
		List<String>  Int_Transition_EndPt_List = new  ArrayList<String>();  
		List<String> Int_Transition_Final_StrtPt = new  ArrayList<String>(); 
		List<String> Int_Transition_Final_EndPt = new  ArrayList<String>(); 
		List<String> Ext_Transition_StartPt_List = new  ArrayList<String>();
		List<String> Ext_Transition_EndPt_List = new  ArrayList<String>();
		List<String> Ext_Transition_Final_StrtPt = new  ArrayList<String>();
		List<String> Ext_Transition_Final_EndPt = new  ArrayList<String>();
		int deadlinesupervision_size = 0;												   /*Get the size of the Deadline supervision*/
		int alivesupervision_size = 0;					  								   /*Get the size of the Alive supervision*/
		int external_logicalsupervision_size = 0;
		int Runnable_List_Size = Runnable_List.size();     								   /*Get the size of the Runnable List*/
        int Deadline_Runnable_List_size = Deadline_Runnable_List.size(); 				   /*Get the size of the Deadline Runnable List*/
        
        /*Get the all mode details from WdgM modes and count the supervision */  
		for (WdgMMode  wdgm_Mode : wdgm_modes ) 
		{
			/*Get the alive supervision count for all modes*/
			alivesupervision_size = alivesupervision_size + wdgm_Mode.getWdgMAliveSupervisions().size();
			/*Get the deadline supervision count for all modes*/
			deadlinesupervision_size = deadlinesupervision_size + wdgm_Mode.getWdgMDeadlineSupervisions().size();
			/*Get the external logical supervision count for all modes*/
			external_logicalsupervision_size = external_logicalsupervision_size + wdgm_Mode.getWdgMExternalLogicalSupervisions().size();
		}
		/* Check both the alivesupervision_size and deadlinesupervision_size should be non-zero*/
		if((alivesupervision_size != 0) && (deadlinesupervision_size !=0))
		{
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
				{
					/*Get the runnable list for Deadline Supervision*/
					Deadline_Runnable_List.add(DeadlineSupervision.getShortName());
				}
				for (WdgMAliveSupervision AliveSupervision:wdgm_mode.getWdgMAliveSupervisions())
				{
					/*Get the runnable list for Alive Supervision*/
					Alive_Runnable_List.add(AliveSupervision.getShortName());	
				}
			}
			
		}
		/* Check alivesupervision_size should be zero and deadlinesupervision_size should be non-zero*/
		else if ((alivesupervision_size == 0) && (deadlinesupervision_size !=0))
		{
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
				{
					/*Get the runnable list for Deadline Supervision*/
					Deadline_Runnable_List.add(DeadlineSupervision.getShortName());
				}
			}
		}
		/* Check alivesupervision_size should be non-zero and deadlinesupervision_size should be zero*/
		else if ((alivesupervision_size != 0) && (deadlinesupervision_size ==0))
		{
			for (WdgMMode  wdgm_mode : wdgm_modes )
			{
				for (WdgMAliveSupervision AliveSupervision:wdgm_mode.getWdgMAliveSupervisions())
				{
				    /*Get the runnable list for Alive Supervision*/
					Alive_Runnable_List.add(AliveSupervision.getShortName());
				}
			}
		}
		/* Check both the alivesupervision_size and deadlinesupervision_size should be zero*/
		else
		{
			/* Runnable is not configured hence no code is generated for Monitoring !!!! */
		}
		/*Print the list of deadline runnables*/
		log.info("Deadline_Runnable_List : " +Deadline_Runnable_List);
		/*Print the list of alive runnables*/
		log.info("Alive_Runnable_List : " +Alive_Runnable_List);
		
		/*Iterate over each element in Deadline_Runnable_List*/
		for (String DeadlineSupervision_Details : Deadline_Runnable_List) 
		{
			/* check whether alive runnable list is present in deadline runnable list or not. */
			if (Alive_Runnable_List.contains(DeadlineSupervision_Details))
			{
				/*If the element is present in Alive_Runnable_List, add it to Runnable_CommonElements_List*/
				Runnable_CommonElements_List.add(DeadlineSupervision_Details);  
			} 
			else 
			{
				/*If the element is not present in Alive_Runnable_List, add it to Runnable_DifferentElements_List*/
				Runnable_DifferentElements_List.add(DeadlineSupervision_Details);
                
			}
		}
		/*Iterate over each element in Alive_Runnable_List*/
		for (String  Aliveupervision_Details: Alive_Runnable_List)
		{
			/* check whether deadline runnable list is not present in alive runnable list or not. */
			if (!Deadline_Runnable_List.contains(Aliveupervision_Details)) 
			{
				/*If the element is not present in Deadline_Runnable_List, add it to Runnable_DifferentElements_List*/
				Runnable_DifferentElements_List.add(Aliveupervision_Details);
			}   
		}
		/* Add all the common runnable elements to runnable list*/
		Runnable_List.addAll(Runnable_CommonElements_List);
		/* Add all the different runnable elements to runnable list*/
		Runnable_List.addAll(Runnable_DifferentElements_List);
		/*Print the runnable list*/
		log.info("Runnable_List : " +Runnable_List);
	
		/*Loop to iterate over the elements of the Runnable_List*/
		for (int i = 0; i < Runnable_List_Size-1; i++) 
		{
			/* Loop to compare adjacent elements and perform sorting*/
		    for (int j = 0; j < Runnable_List_Size-i-1; j++)
		    {
		        if (Runnable_List.get(j).compareTo(Runnable_List.get(j+1)) > 0) 
		        {
		        	/*If the current element is greater than the next element, swap them*/
		            String temp = Runnable_List.get(j);
		            Runnable_List.set(j, Runnable_List.get(j+1));
		            Runnable_List.set(j+1, temp);
		        }
		    }
		}
		/*Store the sorted Runnable_List in the dataModel */
		dataModel.put("Runnable_List",Runnable_List);
		/*Print the sorted runnable list*/
        log.info("Runnable_Sorted_List : " +Runnable_List);
        
        /*Loop to iterate over the elements of the Deadline Runnable List*/
		for (int i = 0; i < Deadline_Runnable_List_size-1; i++) 
		{
			/* Loop to compare adjacent elements and perform sorting*/
		    for (int j = 0; j < Deadline_Runnable_List_size-i-1; j++)
		    {
		        if (Deadline_Runnable_List.get(j).compareTo(Deadline_Runnable_List.get(j+1)) > 0) 
		        {
		        	/*If the current element is greater than the next element, swap them*/
		            String temp = Deadline_Runnable_List.get(j);
		            Deadline_Runnable_List.set(j, Deadline_Runnable_List.get(j+1));
		            Deadline_Runnable_List.set(j+1, temp);
		        }
		    }
		}
		/*Store the sorted Deadline Runnable List in the dataModel */
		dataModel.put("Deadline_Runnable_List",Deadline_Runnable_List);
		/*Print the sorted deadline runnable list*/
        log.info("Deadline_Runnable_Sorted_List : " +Deadline_Runnable_List);
        
        
        /**********************************************************************************************
								Internal Graph of Logical Supervision List Details
        ***********************************************************************************************/ 
        log.info("********************************Internal Logical Supervision Started****************************************");
        /*Iterate over each element in Supervised entity*/
        for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys()) 
        {
        	int count = 0;
        	List<String> Int_CP_Init_Ref_List = new ArrayList<>();
        	List<String> Int_CP_Fnl_Ref_List = new ArrayList<>();
        	log.info("SE Entity :"+supervisedEntity.getShortName());
        	for (IReferenceParameter Int_CP_Initial_Ref : supervisedEntity.getWdgMInternalCheckpointInitialRefs())
        	{
        		Int_CP_Init_Ref_List.add(Int_CP_Initial_Ref.getTargetShortName());

        	}
        	log.info("Int_CP_Init_Ref_List" +Int_CP_Init_Ref_List);
        	int Int_CP_Init_Ref_size = Int_CP_Init_Ref_List.size();
        	log.info("Int_CP_Init_Ref_size" +Int_CP_Init_Ref_size);
        	for (IReferenceParameter Int_CP_Final_Ref : supervisedEntity.getWdgMInternalCheckpointFinalRefs())
        	{
        		Int_CP_Fnl_Ref_List.add(Int_CP_Final_Ref.getTargetShortName());

        	}
        	log.info("Int_CP_Fnl_Ref_List" +Int_CP_Fnl_Ref_List);
        	int Int_CP_Fnl_Ref_size = Int_CP_Init_Ref_List.size();
        	log.info("Int_CP_Fnl_Ref_size" +Int_CP_Fnl_Ref_size);
        	String[] Int_CP_Init_Refer = new String[Int_CP_Init_Ref_List.size()];
        	String[] Int_CP_Fnl_Refer = new String[Int_CP_Fnl_Ref_List.size()];

        	for (WdgMInternalTransition Int_Transition : supervisedEntity.getWdgMInternalTransitions())
        	{
        		log.info("Int transition details");
        		count++; 
        	}
        	log.info("count: " +count);

        	int[] Int_init_done = new int[Int_CP_Init_Ref_List.size()];
        	int[] Int_final_done = new int[Int_CP_Fnl_Ref_List.size()];

        	for(int i=0; ((i< Int_CP_Init_Ref_size) && (i< Int_CP_Fnl_Ref_size));i++)
        	{  
        		Int_CP_Init_Refer[i] = Int_CP_Init_Ref_List.get(i);
        		Int_CP_Fnl_Refer[i] = Int_CP_Fnl_Ref_List.get(i);
        		log.info("Int_CP_Init_Refer:" +Int_CP_Init_Refer[i]);
        		log.info("Int_CP_Fnl_Refer:" +Int_CP_Fnl_Refer[i]);
        		int Int_count = count; 

        		while(Int_count > 0 )  
        		{
        			for (WdgMInternalTransition Int_Transition : supervisedEntity.getWdgMInternalTransitions())
        			{
        				IReferenceParameter Int_Transition_SourceRef = Int_Transition.getWdgMInternalTransitionSourceRef();
        				IReferenceParameter Int_Transition_DestRef = Int_Transition.getWdgMInternalTransitionDestRef();
        				String Int_Transition_SrcRef = Int_Transition_SourceRef.getTargetShortName();
        				log.info("Int_Transition_SrcRef:" +Int_Transition_SrcRef);
        				String Int_Transition_DstRef = Int_Transition_DestRef.getTargetShortName();
        				log.info("Int_Transition_DstRef:" +Int_Transition_DstRef);

        				if((Int_CP_Init_Refer[i].equals(Int_Transition_SrcRef)) && (Int_init_done[i] == 0))
        				{
        					Int_init_done[i]++;
        					String Int_Transition_Details = Int_Transition.getShortName();
        					Dest_CP_Ref = Int_Transition_DstRef;
        					Int_count--;  
        					log.info("Int_count : " +Int_count);
        					Int_Transition_StartPt_List.add(Int_Transition_Details);
        					if((Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i])) && (Int_final_done[i] == 0))
        					{
        						Int_final_done[i]++;
        						String Int_Transition_Details1 = Int_Transition.getShortName();
        						Int_count--;
        						Int_Transition_EndPt_List.add(Int_Transition_Details1);
        					}
        					else
        					{
        						log.info("Destination Checkpoint reference is different from the Internal transition Final Checkpoint.");
     	                	   
        					}
	 
        				}
        				else if(Dest_CP_Ref.equals(Int_Transition_SrcRef))
        				{
        					String Int_Transition_Details = Int_Transition.getShortName();
        					Dest_CP_Ref = Int_Transition_DstRef;
        					Int_count--;
        					Int_Transition_StartPt_List.add(Int_Transition_Details);
        				}
        				else if(Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i]))
        				{
        					Int_count--;
        					log.info("count : " +Int_count);
        				}
        				else
        				{
        					log.info("Destination Checkpoint reference is different from the Internal transition Initial,Final and Source Checkpoint.");
        				}
     
        				if((Dest_CP_Ref.equals(Int_CP_Fnl_Refer[i])) && (Int_final_done[i] == 0))
        				{
        					Int_final_done[i]++;
        					String Int_Transition_Details2 = Int_Transition.getShortName();
        					Int_Transition_EndPt_List.add(Int_Transition_Details2);
        				}
        			}
        			dataModel.put("Int_Transition_StartPt_List",Int_Transition_StartPt_List);
        			log.info("Int_Transition_StartPt_List : " +Int_Transition_StartPt_List);
        			dataModel.put("Int_Transition_EndPt_List",Int_Transition_EndPt_List);
        			log.info("Int_Transition_EndPt_List : " +Int_Transition_EndPt_List);
        			log.info("*****************Next Internal Graph Supervision Iteration Started************************");
        		}
        		Int_Transition_Final_StrtPt.addAll(Int_Transition_StartPt_List);
        		Int_Transition_Final_EndPt.addAll(Int_Transition_EndPt_List);
        		Int_Transition_EndPt_List.clear();
        		Int_Transition_StartPt_List.clear();
        	}
        }
        dataModel.put("Int_Transition_Final_StrtPt",Int_Transition_Final_StrtPt);
        log.info("Int_Transition_Final_StrtPt : " +Int_Transition_Final_StrtPt);
        dataModel.put("Int_Transition_Final_EndPt",Int_Transition_Final_EndPt);
        log.info("Int_Transition_Final_EndPt : " +Int_Transition_Final_EndPt);
        

        /***********************************************************************************************/

        /**********************************************************************************************
							External Graph of Logical Supervision List Details
        ***********************************************************************************************/  

        if((external_logicalsupervision_size != 0))
        {
        	log.info("********************************External Logical Supervision Started****************************************");
        	for (WdgMMode  wdgm_mode : wdgm_modes ) 
        	{
        		for (WdgMExternalLogicalSupervision ExternalLogicalSupervision:wdgm_mode.getWdgMExternalLogicalSupervisions())
        		{ 
        			int count = 0;
        			List<String> Ext_CP_Init_Ref_List = new ArrayList<>();
        			List<String> Ext_CP_Fnl_Ref_List = new ArrayList<>();
        			for(IReferenceParameter Ext_CP_Initial_Ref:ExternalLogicalSupervision.getWdgMExternalCheckpointInitialRefs())
        			{ 
        				Ext_CP_Init_Ref_List.add(Ext_CP_Initial_Ref.getTargetShortName());
        			}
        			log.info("Ext_CP_Init_Ref_List" +Ext_CP_Init_Ref_List);
        			int Ext_CP_Init_Ref_size = Ext_CP_Init_Ref_List.size();

        			for (IReferenceParameter Ext_CP_Final_Ref : ExternalLogicalSupervision.getWdgMExternalCheckpointFinalRefs())
        			{
        				Ext_CP_Fnl_Ref_List.add(Ext_CP_Final_Ref.getTargetShortName());
        			}
        			log.info("Ext_CP_Fnl_Ref_List" +Ext_CP_Fnl_Ref_List);
        			int Ext_CP_Fnl_Ref_size = Ext_CP_Init_Ref_List.size();
        			log.info("Ext_CP_Init_Ref_size" +Ext_CP_Init_Ref_size);
        			log.info("Ext_CP_Fnl_Ref_size" +Ext_CP_Fnl_Ref_size);
        			String[] Ext_CP_Init_Refer = new String[Ext_CP_Init_Ref_List.size()];
        			String[] Ext_CP_Fnl_Refer = new String[Ext_CP_Fnl_Ref_List.size()];
        			for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
        			{
        				count++; 
        			}
        			log.info("count: " +count);
        			int[] Ext_init_done = new int[Ext_CP_Init_Ref_List.size()];
        			int[] Ext_final_done = new int[Ext_CP_Fnl_Ref_List.size()];

        			for(int i=0; ((i< Ext_CP_Init_Ref_size) && (i< Ext_CP_Fnl_Ref_size));i++)
        			{  
        				Ext_CP_Init_Refer[i] = Ext_CP_Init_Ref_List.get(i);
        				Ext_CP_Fnl_Refer[i] = Ext_CP_Fnl_Ref_List.get(i);
        				log.info("Ext_CP_Init_Refer:" +Ext_CP_Init_Refer[i]);
        				log.info("Ext_CP_Fnl_Refer:" +Ext_CP_Fnl_Refer[i]);
        				int Ext_count = count;

        				while(Ext_count > 0)  
        				{
        					for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
        					{
        						IReferenceParameter Ext_Transition_SourceRef = Ext_Transition.getWdgMExternalTransitionSourceRef();
        						IReferenceParameter Ext_Transition_DestRef = Ext_Transition.getWdgMExternalTransitionDestRef();
        						String Ext_Transition_SrcRef = Ext_Transition_SourceRef.getTargetShortName();
        						log.info("Ext_Transition_SrcRef:" +Ext_Transition_SrcRef);
        						String Ext_Transition_DstRef = Ext_Transition_DestRef.getTargetShortName();
        						log.info("Ext_Transition_DstRef:" +Ext_Transition_DstRef);
	
        						if((Ext_CP_Init_Refer[i].equals(Ext_Transition_SrcRef)) && (Ext_init_done[i] == 0))
        						{
        							Ext_init_done[i]++;
        							String Ext_Transition_Details = Ext_Transition.getShortName();
        							Dest_CP_Ref = Ext_Transition_DstRef;
        							Ext_count--;  
        							Ext_Transition_StartPt_List.add(Ext_Transition_Details);
        							if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
        							{
        								Ext_final_done[i]++;
        								String Ext_Transition_Details1 = Ext_Transition.getShortName();
        								Ext_count--;
        								Ext_Transition_EndPt_List.add(Ext_Transition_Details1);
        							}
        							else
        							{
        								log.info("Destination Checkpoint reference is different from the External transition Final Checkpoint.");
        							}
		 
        						}
        						else if(Dest_CP_Ref.equals(Ext_Transition_SrcRef))
        						{
        							String Ext_Transition_Details = Ext_Transition.getShortName();	
        							Dest_CP_Ref = Ext_Transition_DstRef;
        							Ext_count--;
        							log.info("Ext_count : " +Ext_count);
        							Ext_Transition_StartPt_List.add(Ext_Transition_Details);
        						}
        						else if(Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i]))
        						{
        							Ext_count--;
        							log.info("Ext_count : " +Ext_count);
        						}
        						else
        						{
        							log.info("Destination Checkpoint reference is different from the External transition Initial,Final and Source Checkpoint.");
        						}
	     
        						if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
        						{
        							Ext_final_done[i]++;
        							String Ext_Transition_Details2 = Ext_Transition.getShortName();
        							Ext_Transition_EndPt_List.add(Ext_Transition_Details2);
        						}
        					}
        					dataModel.put("Ext_Transition_StartPt_List",Ext_Transition_StartPt_List);
        					log.info("Ext_Transition_StartPt_List : " +Ext_Transition_StartPt_List);
        					dataModel.put("Ext_Transition_EndPt_List",Ext_Transition_EndPt_List);
        					log.info("Ext_Transition_EndPt_List : " +Ext_Transition_EndPt_List);

        				}
        				Ext_Transition_Final_StrtPt.addAll(Ext_Transition_StartPt_List);
        				Ext_Transition_Final_EndPt.addAll(Ext_Transition_EndPt_List);
        				Ext_Transition_EndPt_List.clear();
        				Ext_Transition_StartPt_List.clear();
        				log.info("*****************Next External Graph Supervision Iteration Started************************");
        			}
        		}
        	}	
        	dataModel.put("Ext_Transition_Final_StrtPt",Ext_Transition_Final_StrtPt);
        	log.info("Ext_Transition_Final_StrtPt : " +Ext_Transition_Final_StrtPt);
        	dataModel.put("Ext_Transition_Final_EndPt",Ext_Transition_Final_EndPt);
        	log.info("Ext_Transition_Final_EndPt : " +Ext_Transition_Final_EndPt);
        }
		try
		{
		    IInputFile inputFile = pContext.getInputFile("rbf_SftyHw_WdgM_Hook_RteCfg_h.ftl");
            IOutputFile outputFile = pContext.getOutputFile("rbf_SftyHw_WdgM_Hook_RteCfg.h");
            inputFile.processAsTemplate(dataModel, outputFile);
		}
		catch(Exception exception) 
		{
			log.error(exception.getMessage());
		}
	}
	/**********************************************************************************************
	Function Name : generateHeader_rbf_SftyHw_WdgM_BSWMD_arxml
	Description   : To generate output file 'rbf_SftyHw_WdgM_BSWMD.arxml' by using freemarker template 
				    file rbf_SftyHw_WdgM_BSWMD_arxml.ftl as input.
	Parameters    : IContext
	***********************************************************************************************/
	private void generateHeader_rbf_SftyHw_WdgM_Cfg_BSWMD_arxml( IContext pContext, EcucValues ecucValues)
	{

		log.info("[generateHeader_rbf_SftyHw_WdgM_BSWMD_arxml] function started");
		Map<String , Object> dataModel = new HashMap<>();
		dataModel.put("YEAR", YEAR);
		   
		List<WdgMMode> wdgm_modes = ecucValues.getWdgM().getWdgMConfigSet().getWdgMModes();
		int external_logicalsupervision_size = 0;					   							    	 /*Get the size of the External Logical supervision*/
		
		List<String> Ext_Transition_StartPt_List = new ArrayList<>();									/*Create a new ArrayList to external transition start point names*/
	    List<String> Ext_Transition_EndPt_List = new ArrayList<>();										/*Create a new ArrayList to external transition Supervised Entity end point names*/
	    
	    List<String> Ext_Transition_Final_StrtPt = new ArrayList<>();									/*Create a new ArrayList to external transition final start point names*/
	    List<String> Ext_Transition_Final_EndPt = new ArrayList<>();									/*Create a new ArrayList to external transition final end point names*/
	   	
	    List<String> Ext_Transition_CPStrt_List = new ArrayList<>();									/*Create a new ArrayList to external transition checkpoint start point names*/
	    List<String> Ext_Transition_CPEnd_List = new ArrayList<>();										/*Create a new ArrayList to external transition checkpoint end point names*/
	    List<String> Ext_Transition_Final_CPStrt = new ArrayList<>();									/*Create a new ArrayList to external transition final checkpoint start point names*/
	    List<String> Ext_Transition_Final_CPEnd = new ArrayList<>();									/*Create a new ArrayList to external transition final supervised entity start point names*/
	   
	    List<Float> Ext_Transition_TE_Start_List = new ArrayList<>();									/*Create a new ArrayList to external transition checkpoint timing event start point values*/
	    List<Float> Ext_Transition_TE_End_List = new ArrayList<>();										/*Create a new ArrayList to external transition checkpoint timing event end point values*/
	    List<Float> Ext_Transition_Final_TE_Start_List = new ArrayList<>();								/*Create a new ArrayList to external transition checkpoint final timing event start point values*/
	    List<Float> Ext_Transition_Final_TE_End_List = new ArrayList<>();								/*Create a new ArrayList to external transition checkpoint final timing event end point values*/
	    float timingEventInSeconds = 0;                                                                 /* Get the timingEvent In Seconds*/
	    String[] words;																					/*Get the words details from checkpoint reference*/
	    
       /*Get the all mode details from WdgM modes and count the supervision */  
		for (WdgMMode  wdgm_Mode : wdgm_modes ) 
		{
			/*Get the external logical supervision count for all modes*/
			external_logicalsupervision_size = external_logicalsupervision_size + wdgm_Mode.getWdgMExternalLogicalSupervisions().size();
		}
		/**********************************************************************************************
			External Graph of Logical Supervision List Details
		 ***********************************************************************************************/  
		/*Check if external_logicalsupervision_size is not equal to 0.*/
		if((external_logicalsupervision_size != 0))
		{
			log.info("********************************External Logical Supervision Started****************************************");
			for (WdgMMode  wdgm_mode : wdgm_modes ) 
			{
				for (WdgMExternalLogicalSupervision ExternalLogicalSupervision:wdgm_mode.getWdgMExternalLogicalSupervisions())
				{ 
					int count = 0;
					List<String> Ext_CP_Init_Ref_List = new ArrayList<>();
					List<String> Ext_CP_Fnl_Ref_List = new ArrayList<>();
					for(IReferenceParameter Ext_CP_Initial_Ref:ExternalLogicalSupervision.getWdgMExternalCheckpointInitialRefs())
					{ 
						Ext_CP_Init_Ref_List.add(Ext_CP_Initial_Ref.getTargetShortName());
					}
					log.info("Ext_CP_Init_Ref_List" +Ext_CP_Init_Ref_List);
					int Ext_CP_Init_Ref_size = Ext_CP_Init_Ref_List.size();

					for (IReferenceParameter Ext_CP_Final_Ref : ExternalLogicalSupervision.getWdgMExternalCheckpointFinalRefs())
					{
						Ext_CP_Fnl_Ref_List.add(Ext_CP_Final_Ref.getTargetShortName());
					}
					log.info("Ext_CP_Fnl_Ref_List" +Ext_CP_Fnl_Ref_List);
					int Ext_CP_Fnl_Ref_size = Ext_CP_Init_Ref_List.size();
					log.info("Ext_CP_Init_Ref_size" +Ext_CP_Init_Ref_size);
					log.info("Ext_CP_Fnl_Ref_size" +Ext_CP_Fnl_Ref_size);
					String[] Ext_CP_Init_Refer = new String[Ext_CP_Init_Ref_List.size()];
					String[] Ext_CP_Fnl_Refer = new String[Ext_CP_Fnl_Ref_List.size()];
					for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
					{
						count++; 
					}
					log.info("count: " +count);
					int[] Ext_init_done = new int[Ext_CP_Init_Ref_List.size()];
					int[] Ext_final_done = new int[Ext_CP_Fnl_Ref_List.size()];

					for(int i=0; ((i< Ext_CP_Init_Ref_size) && (i< Ext_CP_Fnl_Ref_size));i++)
					{  
							Ext_CP_Init_Refer[i] = Ext_CP_Init_Ref_List.get(i);
							Ext_CP_Fnl_Refer[i] = Ext_CP_Fnl_Ref_List.get(i);
							log.info("Ext_CP_Init_Refer:" +Ext_CP_Init_Refer[i]);
							log.info("Ext_CP_Fnl_Refer:" +Ext_CP_Fnl_Refer[i]);
							int Ext_count = count;

							while(Ext_count > 0)  
							{
								for (WdgMExternalTransition Ext_Transition : ExternalLogicalSupervision.getWdgMExternalTransitions())
								{
									IReferenceParameter Ext_Transition_SourceRef = Ext_Transition.getWdgMExternalTransitionSourceRef();
									IReferenceParameter Ext_Transition_DestRef = Ext_Transition.getWdgMExternalTransitionDestRef();
									String Ext_Transition_SrcRef = Ext_Transition_SourceRef.getTargetShortName();
									log.info("Ext_Transition_SrcRef:" +Ext_Transition_SrcRef);
									String Ext_Transition_DstRef = Ext_Transition_DestRef.getTargetShortName();
									log.info("Ext_Transition_DstRef:" +Ext_Transition_DstRef);
		
									if((Ext_CP_Init_Refer[i].equals(Ext_Transition_SrcRef)) && (Ext_init_done[i] == 0))
									{
										Ext_init_done[i]++;
										String Ext_Transition_Details = Ext_Transition.getShortName();
										String CP_Ref = Ext_Transition_SrcRef;
										log.info("Ext_Transition_Details : " +Ext_Transition_Details);
										log.info("CP_Ref : " +CP_Ref);
										Dest_CP_Ref = Ext_Transition_DstRef;
										log.info("Dest_CP_Ref : " +Dest_CP_Ref);
										Ext_count--;  
										log.info("Ext_count : " +Ext_count);
										Ext_Transition_StartPt_List.add(Ext_Transition_Details);
										Ext_Transition_CPStrt_List.add(CP_Ref);
										// Split the string into words
										words = CP_Ref.split("_");
										Pattern pattern = Pattern.compile("(\\d+)ms");
										// Iterate through the words and extract number details
										for (String word : words) 
										{
											Matcher matcher = pattern.matcher(word);
											while (matcher.find()) 
											{
												String timer = matcher.group(1);
												log.info("Timer detail: " +timer);
	                
												float timerInMillis = Float.parseFloat(timer);
												timingEventInSeconds = timerInMillis / 1000;

												log.info("Timing Event in seconds: " + timingEventInSeconds);
	                
											}
										}
										Ext_Transition_TE_Start_List.add(timingEventInSeconds);
										if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
										{
											Ext_final_done[i]++;
											log.info("Ext_Transition_Details : ");
											String Ext_Transition_Details1 = Ext_Transition.getShortName();
											String CP_Ref1 = Dest_CP_Ref;
											log.info("Ext_Transition_Details : " +Ext_Transition_Details1);
											log.info("CP_Ref : " +CP_Ref1);
											Ext_count--;
											log.info("Ext_count : " +Ext_count);
											Ext_Transition_EndPt_List.add(Ext_Transition_Details1);
											Ext_Transition_CPEnd_List.add(CP_Ref1);
											// Split the string into words
											words = CP_Ref.split("_");
											Pattern pattern1 = Pattern.compile("(\\d+)ms");
											// Iterate through the words and extract number details
											for (String word : words) 
											{
												Matcher matcher = pattern1.matcher(word);
												while (matcher.find()) 
												{
													String timer = matcher.group(1);
													log.info("Timer detail: " +timer);
		                
													float timerInMillis = Float.parseFloat(timer);
													timingEventInSeconds = timerInMillis / 1000;

													log.info("Timing Event in seconds: " + timingEventInSeconds);
		                
												}
											}
											Ext_Transition_TE_End_List.add(timingEventInSeconds);
 	        
										}
										else
										{
											log.info("Destination Checkpoint reference is different from the External transition Final Checkpoint.");
										}
			 
									}
									else if(Dest_CP_Ref.equals(Ext_Transition_SrcRef))
									{
										String Ext_Transition_Details = Ext_Transition.getShortName();
										String CP_Ref = Dest_CP_Ref;
										log.info("Ext_Transition_Details : " +Ext_Transition_Details);
										log.info("CP_Ref : " +CP_Ref);
										Dest_CP_Ref = Ext_Transition_DstRef;
										log.info("Dest_CP_Ref : " +Dest_CP_Ref);
										Ext_count--;
										log.info("Ext_count : " +Ext_count);
										Ext_Transition_StartPt_List.add(Ext_Transition_Details);
										Ext_Transition_CPStrt_List.add(CP_Ref);
										// Split the string into words
										words = CP_Ref.split("_");
										Pattern pattern = Pattern.compile("(\\d+)ms");
										// Iterate through the words and extract number details
										for (String word : words) 
										{
											Matcher matcher = pattern.matcher(word);
											while (matcher.find()) 
											{
												String timer = matcher.group(1);
												log.info("Timer detail: " +timer);
	                
												float timerInMillis = Float.parseFloat(timer);
												timingEventInSeconds = timerInMillis / 1000;

												log.info("Timing Event in seconds: " + timingEventInSeconds);
	                
											}
										}
										Ext_Transition_TE_Start_List.add(timingEventInSeconds);
	
									}
									else if(Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i]))
									{
										Ext_count--;
										log.info("Ext_count : " +Ext_count);
									}
									else
									{
										log.info("Destination Checkpoint reference is different from the External transition Initial,Final and Source Checkpoint.");
									}
		     
									if((Dest_CP_Ref.equals(Ext_CP_Fnl_Refer[i])) && (Ext_final_done[i] == 0))
									{
										Ext_final_done[i]++;
										String Ext_Transition_Details2 = Ext_Transition.getShortName();
										Ext_Transition_EndPt_List.add(Ext_Transition_Details2);
										log.info("Ext_Transition_Details2 : " +Ext_Transition_Details2);
										String CP_Ref = Dest_CP_Ref;
										log.info("Ext_Transition_Details2 : " +Ext_Transition_Details2);
										log.info("CP_Ref : " +CP_Ref);
										Ext_Transition_CPEnd_List.add(CP_Ref);
										// Split the string into words
										words = CP_Ref.split("_");
										Pattern pattern = Pattern.compile("(\\d+)ms");
										// Iterate through the words and extract number details
										for (String word : words) 
										{
											Matcher matcher = pattern.matcher(word);
											while (matcher.find()) 
											{
												String timer = matcher.group(1);
												log.info("Timer detail: " +timer);
	                
												float timerInMillis = Float.parseFloat(timer);
												timingEventInSeconds = timerInMillis / 1000;

												log.info("Timing Event in seconds: " + timingEventInSeconds);
	                
											}
										}
										Ext_Transition_TE_End_List.add(timingEventInSeconds);
	
									}
								}
								dataModel.put("Ext_Transition_StartPt_List",Ext_Transition_StartPt_List);
								log.info("Ext_Transition_StartPt_List : " +Ext_Transition_StartPt_List);
								dataModel.put("Ext_Transition_EndPt_List",Ext_Transition_EndPt_List);
								log.info("Ext_Transition_EndPt_List : " +Ext_Transition_EndPt_List);
								dataModel.put("Ext_Transition_CPStrt_List",Ext_Transition_CPStrt_List);
								log.info("Ext_Transition_CPStrt_List : " +Ext_Transition_CPStrt_List);
								dataModel.put("Ext_Transition_CPEnd_List",Ext_Transition_CPEnd_List);
								log.info("Ext_Transition_CPEnd_List : " +Ext_Transition_CPEnd_List);
								dataModel.put("Ext_Transition_TE_End_List",Ext_Transition_TE_End_List);
								log.info("Ext_Transition_TE_End_List : " +Ext_Transition_TE_End_List);
								dataModel.put("Ext_Transition_TE_Start_List",Ext_Transition_TE_Start_List);
								log.info("Ext_Transition_TE_Start_List : " +Ext_Transition_TE_Start_List);

							}
							Ext_Transition_Final_StrtPt.addAll(Ext_Transition_StartPt_List);
							Ext_Transition_Final_EndPt.addAll(Ext_Transition_EndPt_List);
							Ext_Transition_Final_CPStrt.addAll(Ext_Transition_CPStrt_List);
							Ext_Transition_Final_CPEnd.addAll(Ext_Transition_CPEnd_List);
							Ext_Transition_Final_TE_Start_List.addAll(Ext_Transition_TE_Start_List);
							Ext_Transition_Final_TE_End_List.addAll(Ext_Transition_TE_End_List);
							Ext_Transition_EndPt_List.clear();
							Ext_Transition_StartPt_List.clear();
							Ext_Transition_CPStrt_List.clear();
							Ext_Transition_CPEnd_List.clear();
							Ext_Transition_TE_Start_List.clear();
							Ext_Transition_TE_End_List.clear();
							log.info("*****************Next External Graph Supervision Iteration Started************************");
					}
				}
			}	
			dataModel.put("Ext_Transition_Final_StrtPt",Ext_Transition_Final_StrtPt);
			log.info("Ext_Transition_Final_StrtPt : " +Ext_Transition_Final_StrtPt);
			dataModel.put("Ext_Transition_Final_EndPt",Ext_Transition_Final_EndPt);
			log.info("Ext_Transition_Final_EndPt : " +Ext_Transition_Final_EndPt);
			dataModel.put("Ext_Transition_Final_CPStrt",Ext_Transition_Final_CPStrt);
			log.info("Ext_Transition_Final_CPStrt : " +Ext_Transition_Final_CPStrt);
			dataModel.put("Ext_Transition_Final_CPEnd",Ext_Transition_Final_CPEnd);
			log.info("Ext_Transition_Final_CPEnd : " +Ext_Transition_Final_CPEnd);
			dataModel.put("Ext_Transition_Final_TE_Start_List",Ext_Transition_Final_TE_Start_List);
			log.info("Ext_Transition_Final_TE_Start_List : " +Ext_Transition_Final_TE_Start_List);
			dataModel.put("Ext_Transition_Final_TE_End_List",Ext_Transition_Final_TE_End_List);
			log.info("Ext_Transition_Final_TE_End_List : " +Ext_Transition_Final_TE_End_List);
		}
    	try
    	{
    		IInputFile inputFile = pContext.getInputFile("rbf_SftyHw_WdgM_Cfg_BSWMD_arxml.ftl");
    		IOutputFile outputFile = pContext.getOutputFile("rbf_SftyHw_WdgM_Cfg_BSWMD.arxml");
    		inputFile.processAsTemplate(dataModel, outputFile);
    	}
    	catch(Exception exception) 
    	{
    		log.error(exception.getMessage());
    	}

	}
	
}


