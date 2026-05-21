import com.bosch.fcde.ci.builds.artifacts.CiBuildArtifactType

plugins {
    alias(libs.plugins.swpkg)
    alias(libs.plugins.repos)
    alias(libs.plugins.testguide)
}

/*
 * Reference project CI build bin artifact to be downloaded for test execution.
 *
 * The configuration below has to match the output artifacts of the SW Build as configuration in the cx_config.yml file.
 * Full documentation: https://pages.github.boschdevcloud.com/BoschTestForge/gradle-fcde-ci-builds-plugin/main
 */
val refProjectBuildBin = ci.githubCiCascadedBuildArtifacts(repo = "PS-EC-SwDevelopment/PRJ-VCUIntPF2_0",
    branch = "SftyHw/main-conanfile", artifactTypes = listOf(CiBuildArtifactType.BIN))

dependencies {
    // Set the bin artifact as runtime dependency to make the built SW available for the test automation
    runtime(refProjectBuildBin)

    // Use the test automation reference library to ease development of automated tests with ecu.test
    testRuntime("com.bosch.eps.ta:RefLib:1.0.2")
}

/*
 * For development of automated tests with ecu.test, you can execute the "openTest" task that builds the ecu.test
 * workspace from your sources and libraries (referenced in the "testRuntime" dependency configuration):
 * >> cd test
 * >> .\gradlew openTest
 */
