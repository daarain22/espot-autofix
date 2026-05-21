                               +-------------------------------------------------------+
                               |                                                       |
                               |    **     **                             **     **    |
                               |   * *     * *      Cubas - Mem-Tool     * *     * *   |
                               |  *  *******  *    Estimate number of   *  *******  *  |
                               |  *  *     *  *        reachable        *  *     *  *  |
                               |  *  *******  *     driving cycles      *  *******  *  |
                               |   * *     * *                           * *     * *   |
                               |    **     **                             **     **    |
                               |                                                       |
                               +-------------------------------------------------------+
                               |                            by CDG-SMT/ESA - M.Besemer |
                               +-------------------------------------------------------+                                      

1. Introduction:
================ 
    The script Fahrzyklenrechner.pl is used to calculate the reachable driving cycles, based on a XML-File as input. 
    This file contains the flash-configuration and the block configuration. Because the new Cubas Emulation (FEE, used  
    in MDG1 and TDG1) uses a round robin emulation concept, the proven "Fahrzyklenrechner" in Excel is not able to 
    calculate good results.
    As input for the simulation-script the output file of the configuration script can be used without any 
    modifications. The simulation script will then start simulating a firstinitialization and the driving cycles. The 
    simulation is finished if:
    - the erase-cycles of one sector will be reached
    - if the estimated (calculated) driving cycles will differ with less then 5% compared with the average value of the 
      last 5 sector changes and the number of requested simulation cycles were reached.
    
    Depending on the given parameters, different files will be generated.

2. Configurationfile:
=====================
    The configuration file will be generated during softwarebuild by the configuration script of the Fee. Nevertheless 
    it could be nesessary to change settings in the file to adapt the simulation to an other usecase (e.g. other ECU).
    If you do not have any configuration file, you have to generate one with an editor. The generated report file 
    contains (much) more parameter, but the simulation script currently uses only the following parameters for the
    driving cycle calculation/simulation:

2.1.    General configuration parameter <FEE_GENERAL>
        ---------------------------------------------
2.1.1   <FEE_GENERAL><FEE_VIRTUAL_PAGE_SIZE>
        This TAG describes the page size which is used by the Fee. Normaly this value depends only from the HW. If you 
        use several flashes with different Page-Sizes, the greatest one is the page size which is internally used as  
        virtual page size by the FEE.

2.2.    Published parameter<FEE_PUBLISHED_INFORMATION>
        ----------------------------------------------
2.2.1   <FEE_PUBLISHED_INFORMATION><FEE_BLOCK_OVERHEAD>
        This is the overhead which is used by the emulation. This value should not be modified by the user, because the
        value depends on the FEE implementation.

2.3.    Flash-Properties <FEE_FLASH_PROP>
        ---------------------------------
        This section describes the flash-configuration of the used controller. For each available sector you need one
        section <FEE_FLASH_SECTOR>
2.3.1   Flash-Sektor configuration <FEE_FLASH_PROP><FEE_FLASH_SECTOR>
2.3.1.1 Sector-Size in Byte <FEE_FLASH_PROP><FEE_FLASH_SECTOR><SEC_SIZE_BYTE>
        This is the sector size. Currently only flash sectors with same size are supported by the driving cycle 
        simulator. The Fee ECU software supports still sectors with different size, but not this simulation script.
        --> Sektorsize of first sector is used for all other sectors (attention: it is not guaranteed that the used
            XML->Simple reads in the sectors always in the same order -> you should configure the same size for all 
            sectors)
2.3.1.2 Erase-Cycles <FEE_FLASH_PROP><FEE_FLASH_SECTOR><ERASE_CYCLES>
        Erase-Cycles of this sector. Currently only flash sectors with same erase cycles are supported by the driving 
        cycle simulator. The Fee ECU software supports still sectors with different erase cycles, but not this 
        simulation script. 
        --> Sektorsize of first sector is used for all other sectors (attention: it is not guaranteed that the used
            XML->Simple reads in the sectors always in the same order -> you should configure the same size for all 
            sectors)

2.4.    Block-Configuration <FEE_BLOCKDESCRIPTOR>
        -----------------------------------------
        This section contains the block configuration for the current simulated project. For each available block you 
        need a section <FEE_BLOCK_PROP>
2.4.1   Blockname <FEE_BLOCKDESCRIPTOR><FEE_BLOCK_PROP><FEE_BLOCK_SHORT_NAME>
        This is the blockname. The blockname is used in the report file(s) to show block specific information.
2.4.2   Blocksize <FEE_BLOCKDESCRIPTOR><FEE_BLOCK_PROP><FEE_BLOCK_SIZE>
        This is the netto size of a block in byte. Inside the flash the real used size is 
        (<FEE_BLOCK_SIZE>+<FEE_BLOCK_OVERHEAD>) under considering the page boundaries (each block starts on a new page)
2.4.3   WriteCycles <FEE_BLOCKDESCRIPTOR><FEE_BLOCK_PROP><FEE_NUMBER_OF_WRITE_CYCLES>
        Here you have to configure how often a block is written during a driving cycle. 
2.4.4   Security-Level <FEE_BLOCKDESCRIPTOR><FEE_BLOCK_PROP><FEE_SEC_LEVEL>
        If a block has security level of 1, each writing of this block leads to one new copy of this block in the flash.
        In case of Security-Level of 2, 2 identical copies of the same block will be written to the flash.
2.4.5.  BlockIndex <FEE_BLOCKDESCRIPTOR><FEE_BLOCK_PROP><FEE_NVM_BLK_IDX>
        The blockindex is a number which is used to bring the blocks in a fixed order. In each simulated driving cycle,
        the block with the lowest number is written first, the block with the highest number is written as last block.
        If you configure the same FEE_NVM_BLK_IDX for 2 blocks, the script will abort with an error-message.

3.  Starting a simulation
=========================
3.1.    Parameters
        ----------
        The script Fahrzyklenrechner.pl has 5 parameters:
        /CONFIG=filename.txt .... filename of configuration file which contains information to the write frequency of 
                                  the blocks
        [/REPORT=filename.txt] .. Filename with configuration from software build (Fee_Report.txt)								  
        [/statistic] ............ optional parameter to generate .csv file for more detailed analysis in e.g. Excel
                                  with this statistic information you can see how the scritp internal works. Not more.
        [/cycles=1000] .......... minimum number of driving cycles which are used for the simulation. Default value 
                                  (if no parameter is given to the script) is 100. 
        [/sector_details] ....... shows details about sector usage for the first sector changes (Attention: Simulation 
                                  time will increase!)
                                  This is only an additional information how the script is internal working.
        [/MAX_DRVCYCLES=50000] .. Maximum numbers of driving cycles, used only from CC-AS
        /help ................... show this document on the screen	
		
3.2     Driving Cycle simulation
        ------------------------
        The script has only one recommended parameter: Name of file with the XML-Configuration.
        
3.2.1   For a simple simulation you can call the script e.g.:
            fahrzyklenrechner.pl /config=Fee_Report_Minimal.txt

        The configurationfile Fee_Report_Minimal.txt is expected in the same directory like the simulation script.
        After a successfull driving cycle simulation, you will see the following screen (simulation results are 
        different!)

                                    +-------------------------------------------------------+
                                    |                                                       |
                                    |    **     **                             **     **    |
                                    |   * *     * *      Cubas - Mem-Tool     * *     * *   |
                                    |  *  *******  *    Estimate number of   *  *******  *  |
                                    |  *  *     *  *        reachable        *  *     *  *  |
                                    |  *  *******  *     driving cycles      *  *******  *  |
                                    |   * *     * *                           * *     * *   |
                                    |    **     **                             **     **    |
                                    |                                                       |
                                    +-------------------------------------------------------+
                                    | version 0.1.0              by CDG-SMT/ESA - M.Besemer |
                                    +-------------------------------------------------------+


                Checking input parameter...
                parameter[0] /config=Fee_Report_Minimal.txt

                Used file for configuration data: Fee_Report_Minimal.txt
                ........

                +-----------------------------------------------------------------------------------------
                | Driving Cycle simulation finished successfully. Detailed analysis can be found in file:
                | cubas_fee_driving_cycle_simulation.txt
                |
                | Results:
                | Number of simulated driving cycles 103
                | Reachable driving cycles 613095
                | WriteRequest during simulation 413
                | Sectorchanges during simulation 85
                +-----------------------------------------------------------------------------------------

                Simulationsdauer in Minuten:Sekunden = 0:0

        In this example 103 driving cycles have been simulated. As result 613095 driving cycles could be reached. 
        During the simulation 413 write requests have happened and 85 sector changes were necessary. The time for this
        simulation was <1sec.

        Additional to the result, printed on the screen, you will become the following report file:
        cubas_fee_driving_cycle_simulation.txt

        In the generated report file you see more details to the simulation and the results. Above the nice big arrow,
        you see the input parameter for the simulation, after the arrow the result of the simulation.



