package rbfsftyhwwdgm;


import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;
import java.util.Set;

import com.bosch.bct.javaaction.accessors.IReferenceParameter;
import com.bosch.bct.javaaction.context.interfaces.IContext;
import com.bosch.bct.javaaction.context.interfaces.IJavaAction;
import com.bosch.bct.javaaction.context.interfaces.ILog;

import ecucvalues.EcucValues;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMAliveSupervision;
import ecucvalues.WdgM.WdgMConfigSet.WdgMMode.WdgMDeadlineSupervision;
import ecucvalues.WdgM.WdgMGeneral;
import ecucvalues.WdgM.WdgMGeneral.WdgMSupervisedEntity;
import ecucvalues.WdgM.WdgMGeneral.WdgMSupervisedEntity.WdgMCheckpoint;


/**********************************************************************************************
 * Class name : Rbf_SftyHw_WdgM_Validator
 * Description: This Rbf_SftyHw_WdgM_Validator class implements IJavaAction context that contains all
 *              input/output files,logging utilities as well as access to models.This class also
 *              contains multiple conditions for Validation.
 ************************************************************************************************/
public class Rbf_SftyHw_WdgM_Validator implements IJavaAction
{
    static ILog log;

    @Override
    public void run(IContext pContext)
    {
        log = pContext.getLog();
        log.info("[Rbf_SftyHw_WdgM_Validator] action started");
        EcucValues ecucValues = pContext.getModel(EcucValues.class);
        Rbf_SftyHw_WdgM_ErrorMessage message;
        

        WdgMGeneral wdgmGeneral = ecucValues.getWdgM().getWdgMGeneral();						/*Create a new ArrayList to store the wdgm General details .*/
        List<String> Checkpoints = new ArrayList<>();                   						/*Create a new ArrayList to store the configured checkpoint names.*/
        int deadlinesupervision_size = 0;                                      					/*Get the size of the configured Deadline Supervision*/
        int alivesupervision_size = 0;									 						/*Get the size of the configured Alive Supervision*/
        List<WdgMMode> wdgm_modes=ecucValues.getWdgM().getWdgMConfigSet().getWdgMModes(); 		/*Create a new ArrayList to store the mode details.*/
        List<String> AliveSupervisionCheckpointRefs =  new  ArrayList<String>(); 				/*Create a new ArrayList to store the Alive supervision checkpoints.*/
        List<String> Deadline_StartCheckpointRefs =  new  ArrayList<String>();					/*Create a new ArrayList to store the Deadline supervision start checkpoints.*/
        List<String> Deadline_StopCheckpointRefs =  new  ArrayList<String>();					/*Create a new ArrayList to store the Deadline supervision stop checkpoints.*/
        List<String> SupervisedEntityList = new ArrayList<>();									/*Create a new ArrayList to store the Supervised Entity.*/
        List<String> Alive_Runnable_List=new ArrayList<String>(); 
        List<String> Deadline_Runnable_List=new ArrayList<String>();
        int matchingWords = 0;
        
        /*Iterating over each supervised entity in the wdgmGeneral*/
        for(WdgMSupervisedEntity supervisedEntity : wdgmGeneral.getWdgMSupervisedEntitys())
        {
        	/*Iterating over each checkpoint in the supervised entity*/
            for(WdgMCheckpoint checkpoint : supervisedEntity.getWdgMCheckpoints())
            {
            	/*Adding the short name of the checkpoint to the Checkpoints list*/
                Checkpoints.add(checkpoint.getShortName());
            }
        }
        /*Iterating over each checkpoint details in the Checkpoints list*/
        for (String Checkpoints_Details : Checkpoints)
        {
            int Count = Checkpoints_Details.length();   /*Get the letter count of the checkpoints*/
            /* Print the letter count of the checkpoint details*/
            log.info("The letter count of " + Checkpoints_Details + " is " + Count);
            if (Count <= 55)
            {
            	 /* If the checkpoint name length is within the limit, print the below message*/
                log.info("Supervised entity checkpoint name [" + Checkpoints_Details + "] length is less than or equal to 55");
            }
            else
            {
            	 /*If the checkpoint name length exceeds the limit, creating an error message and print the below error message */
                message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: Supervised entity checkpoint name[" + Checkpoints_Details + "]Length is greater than 55. It is required to reduce the length of the supervised entity checkpoints name");
                log.error(message.getName());
            }
            
        }
        
        /*Iterating over each supervised entity in the wdgmGeneral*/
        for (WdgMSupervisedEntity supervised_Entity : wdgmGeneral.getWdgMSupervisedEntitys())
        {
        	/*Adding the short name of the supervised entity to the SupervisedEntity List*/
            SupervisedEntityList.add(supervised_Entity.getShortName());
        }
        /*Iterating over each SupervisedEntity details in the SupervisedEntity List*/
        for (String SupervisedEntityList_Details : SupervisedEntityList)
        {
            int Count = SupervisedEntityList_Details.length();   			 /*Get the letter count of the SupervisedEntity*/
            /* Print the letter count of the SupervisedEntity*/
            log.info("The letter count of " + SupervisedEntityList_Details + " is " + Count);
            if (Count <= 45)
            {
            	/* If the Supervisied Entity name length is within the limit, print the below  message*/
                log.info("Supervisied Entity name [" + SupervisedEntityList_Details + "] length is less than or equal to 45");
            }
            else
            {
            	/*If the Supervisied Entity name length exceeds the limit, creating an error message and print the below error message*/
                message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: Supervisied Entity name[" + SupervisedEntityList_Details + "] length  is greater than expected supervisied Entity name length(45)");
                log.error(message.getName());
            }
            
        }
        
        /*Get the all mode details from WdgM modes and count the supervision */  
		for (WdgMMode  wdgm_Mode : wdgm_modes ) 
		{
			/*Get the alive supervision count for all modes*/
			alivesupervision_size = alivesupervision_size + wdgm_Mode.getWdgMAliveSupervisions().size();
			/*Get the alive supervision count for all modes*/
			deadlinesupervision_size = deadlinesupervision_size + wdgm_Mode.getWdgMDeadlineSupervisions().size();
		}	
		
		/*Checking if alivesupervision_size is not equal to zero*/
        if(alivesupervision_size != 0)
        {
        	/*Iterating over each WdgMMode in wdgm_modes*/
     		for (WdgMMode  wdgm_mode : wdgm_modes ) 
     		{
     			/*Iterating over each AliveSupervision in the current WdgMMode*/
     			for (WdgMAliveSupervision AliveSupervision:wdgm_mode.getWdgMAliveSupervisions())
     			{
     				/*Iterating over each IReferenceParameter in AliveSupervision's checkpoint references*/
     				for(IReferenceParameter AliveCheckPoint : AliveSupervision.getWdgMAliveSupervisionCheckpointRefs())
     				{
     					/*Adding the short name of the checkpoint to the AliveSupervisionCheckpointRefs list*/
     					AliveSupervisionCheckpointRefs.add(AliveCheckPoint.getTargetShortName());	
     				}
     			}
     		}
     	}
        /* Store  the contents of the AliveSupervisionCheckpointRefs list*/
        log.info("AliveSupervisionCheckpointRefs : " +AliveSupervisionCheckpointRefs);
        /* Iterating over each checkpoint in the AliveSupervisionCheckpointRefs list*/
        for (String AliveSupervisionCheckpoint : AliveSupervisionCheckpointRefs)
        {
        	/*Check if the checkpoint name ends with "ChkPnt_Strt"*/
    		if (AliveSupervisionCheckpoint.endsWith("ChkPnt_Strt")) 
    		{
    			/* If the AliveSupervisionCheckpoint reference is referred correctly, print the below  message*/
    			log.info("AliveSupervisionCheckpoint name [" + AliveSupervisionCheckpoint + "] ends with 'ChkPnt_Strt'");
    		} 
    		else 
            {
    			/*If the AliveSupervisionCheckpoint reference is referred incorrectly, creating an error message and print the below error message*/
               message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: Alive SupervisionCheckpoint name [" + AliveSupervisionCheckpoint + "] does not ends with 'ChkPnt_Strt'.Note that WdgM implementation only allowed Start CP for Alive SV");
               log.error(message.getName());
            }
        }
		
        if (alivesupervision_size != 0) 
        {
            /* Iterating over each WdgMMode in wdgm_modes */
            for (WdgMMode wdgm_mode : wdgm_modes)
            {
                /* Iterating over each Alive Supervision in the current WdgMMode */
                for (WdgMAliveSupervision AliveSupervision : wdgm_mode.getWdgMAliveSupervisions())
                {
                    List<String> Alive_Runnable_words = wordByWordSplit(AliveSupervision.getShortName());
                    log.info("Alive_Runnable_words"+ Alive_Runnable_words);
                    Set<String> commonWords = new HashSet<>();
                    /* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
                    for (IReferenceParameter AliveCheckPoint : AliveSupervision.getWdgMAliveSupervisionCheckpointRefs()) 
                    {
                        List<String> Alive_CP_words = wordByWordSplit(AliveCheckPoint.getTargetShortName());
                        log.info("Alive_CP_words" + Alive_CP_words);
                        for (String Alive_Runnable_word : Alive_Runnable_words)
                        {
                            for (String Alive_StartCP_word : Alive_CP_words) 
                            {
                                if (Alive_Runnable_word.equals(Alive_StartCP_word))
                                {
                                    commonWords.add(Alive_Runnable_word);
                                }
                            }
                        }
                    }
                    if (commonWords.size() >= 2)  
                    {
                        /* If the Alive CheckpointRefs are referred correctly, print the below message */
                        log.info("The Alive Supervision Checkpoint Reference is configured correctly");

                    } else {
                        /* If the Alive Supervision Checkpoint Reference is referred incorrectly, creating an error message and print the below error message */
                        message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: The Alive Supervision Checkpoint reference is given incorrectly");
                        log.error(message.getName());
                    }

                }
            }
        }
		
        /*Checking if deadlinesupervision_size is not equal to zero*/
        if(deadlinesupervision_size != 0)
        {
        	/*Iterating over each WdgMMode in wdgm_modes*/
     		for (WdgMMode  wdgm_mode : wdgm_modes ) 
     		{
     			/*Iterating over each DeadlineSupervision in the current WdgMMode*/
     			for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
     			{
     				/*Iterating over each IReferenceParameter in DeadlineSupervision's start checkpoint references*/
     				for(IReferenceParameter Deadline_StartCheckPoint : DeadlineSupervision.getWdgMDeadlineStartRefs())
     				{
     					/*Adding the short name of the checkpoint to the Deadline_StartCheckpointRefs list*/
     					Deadline_StartCheckpointRefs.add(Deadline_StartCheckPoint.getTargetShortName());	
     				}
     			}
     		}
     	}
        /* Store  the contents of the Deadline_StartCheckpointRefs list*/
        log.info("Deadline_StartCheckpointRefs : " +Deadline_StartCheckpointRefs);
        /* Iterating over each checkpoint in the Deadline_StartCheckpointRefs list*/
        for (String Deadline_StartCheckpoint : Deadline_StartCheckpointRefs)
        {
        	/*Check if the checkpoint name ends with "ChkPnt_Strt"*/
    		if (Deadline_StartCheckpoint.endsWith("ChkPnt_Strt")) 
    		{
    			/* If the DeadlineSupervision Start Checkpoint reference is referred correctly, print the below  message*/
    			log.info("Deadline Supervision Start Checkpoint name [" +Deadline_StartCheckpoint+ "] ends with 'ChkPnt_Strt'");
    		} 
    		else 
            {
    			/*If the Deadline Supervision Start Checkpoint reference is referred incorrectly, creating an error message and print the below error message*/
               message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: Deadline Supervision Start Checkpoint name[" + Deadline_StartCheckpoint + "] does not ends with 'ChkPnt_Strt'");
               log.error(message.getName());
            }
        }
        
        if (deadlinesupervision_size != 0) 
        {
            /* Iterating over each WdgMMode in wdgm_modes */
            for (WdgMMode wdgm_mode : wdgm_modes)
            {
                /* Iterating over each Alive Supervision in the current WdgMMode */
                for (WdgMDeadlineSupervision DeadlineSupervision : wdgm_mode.getWdgMDeadlineSupervisions())
                {
                    List<String> Deadline_Runnable_words = wordByWordSplit(DeadlineSupervision.getShortName());
                    log.info("Deadline_Runnable_words" +Deadline_Runnable_words);
                    Set<String> commonWords = new HashSet<>();
                    /* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
                    for (IReferenceParameter DeadlineStartCheckPoint : DeadlineSupervision.getWdgMDeadlineStartRefs()) 
                    {
                        List<String> Deadline_StartCP_words = wordByWordSplit(DeadlineStartCheckPoint.getTargetShortName());
                        log.info("Deadline_StartCP_words" + Deadline_StartCP_words);
                        for (String Deadline_Runnable_word : Deadline_Runnable_words)
                        {
                            for (String Deadline_StartCP_word : Deadline_StartCP_words) 
                            {
                                if (Deadline_Runnable_word.equals(Deadline_StartCP_word))
                                {
                                    commonWords.add(Deadline_Runnable_word);
                                }
                            }
                        }
                    }
                    if (commonWords.size() >= 2) 
                    {
                        /* If the Deadline Start CheckpointRefs are referred correctly, print the below message */
                        log.info("The deadline Supervision Checkpoint Reference is configured correctly");

                    } else {
                        /* If the Deadline Supervision Start Checkpoint Reference is referred incorrectly, creating an error message and print the below error message */
                        message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: The Deadline Supervision Start Checkpoint reference is given incorrectly");
                        log.error(message.getName());
                    }

                }
            }
        }
        
        /*Checking if deadlinesupervision_size is not equal to zero*/
        if(deadlinesupervision_size != 0)
        {
        	/*Iterating over each WdgMMode in wdgm_modes*/
     		for (WdgMMode  wdgm_mode : wdgm_modes ) 
     		{
     			/*Iterating over each DeadlineSupervision in the current WdgMMode*/
     			for (WdgMDeadlineSupervision DeadlineSupervision:wdgm_mode.getWdgMDeadlineSupervisions())
     			{
     				/*Iterating over each IReferenceParameter in DeadlineSupervision's stop checkpoint references*/
     				for(IReferenceParameter Deadline_StopCheckPoint : DeadlineSupervision.getWdgMDeadlineStopRefs())
     				{
     					/*Adding the short name of the checkpoint to the Deadline_StopCheckpointRefs list*/
     					Deadline_StopCheckpointRefs.add(Deadline_StopCheckPoint.getTargetShortName());	
     				}
     			}
     		}
     	}
        /* Store  the contents of the Deadline_StopCheckpointRefs list*/
        log.info("Deadline_StopCheckpointRefs : " +Deadline_StopCheckpointRefs);
        /* Iterating over each checkpoint in the Deadline_StopCheckpointRefs list*/
        for (String Deadline_StopCheckpoint : Deadline_StopCheckpointRefs)
        {
        	/*Check if the checkpoint name ends with "ChkPnt_End"*/
    		if (Deadline_StopCheckpoint.endsWith("ChkPnt_End")) 
    		{
    			/* If the DeadlineSupervision Stop Checkpoint reference is referred correctly, print the below  message*/
    			log.info("Deadline Supervision Stop Checkpoint name ["+ Deadline_StopCheckpoint + "] ends with 'ChkPnt_End' ");
    		} 
    		else 
            {
    			/*If the Deadline Supervision Stop Checkpoint reference is referred incorrectly, creating an error message and print the below error message*/
               message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: Deadline Supervision Stop Checkpoint name  ["+ Deadline_StopCheckpoint + "] does not ends with 'ChkPnt_End'");
               log.error(message.getName());
            }
        }
        
        if (deadlinesupervision_size != 0) 
        {
            /* Iterating over each WdgMMode in wdgm_modes */
            for (WdgMMode wdgm_mode : wdgm_modes)
            {
                /* Iterating over each Alive Supervision in the current WdgMMode */
                for (WdgMDeadlineSupervision DeadlineSupervision : wdgm_mode.getWdgMDeadlineSupervisions())
                {
                    List<String> Deadline_Runnable_words = wordByWordSplit(DeadlineSupervision.getShortName());
                    log.info("Deadline_Runnable_words" +Deadline_Runnable_words);
                    Set<String> commonWords = new HashSet<>();
                    /* Iterating over each IReferenceParameter in AliveSupervision's checkpoint references */
                    for (IReferenceParameter DeadlineStopCheckPoint : DeadlineSupervision.getWdgMDeadlineStopRefs()) 
                    {
                        List<String> Deadline_StopCP_words = wordByWordSplit(DeadlineStopCheckPoint.getTargetShortName());
                        log.info("Deadline_StopCP_words" + Deadline_StopCP_words);
                        for (String Deadline_Runnable_word : Deadline_Runnable_words)
                        {
                            for (String Deadline_StopCP_word : Deadline_StopCP_words) 
                            {
                                if (Deadline_Runnable_word.equals(Deadline_StopCP_word))
                                {
                                    commonWords.add(Deadline_Runnable_word);
                                }
                            }
                        }
                    }
                    if (commonWords.size() >= 2)  
                    {
                        /* If the Deadline Stop CheckpointRefs are referred correctly, print the below message */
                        log.info("The deadline Supervision Stop Checkpoint Reference is configured correctly");

                    } 
                    else 
                    {
                        /* If the Deadline Supervision Stop Checkpoint Reference is referred incorrectly, creating an error message and print the below error message */
                        message = new Rbf_SftyHw_WdgM_ErrorMessage("ERROR: The Deadline Supervision Stop Checkpoint reference is given incorrectly");
                        log.error(message.getName());
                    }

                }
            }
        }
        try 
        {
            
        }
        catch(Exception e)
        {
            e.printStackTrace();
        }
        
        log.info("[Rbf_SftyHw_WdgM_Validator] action finished");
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
   
}
