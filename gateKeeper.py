import os, re
from posixpath import split

#build local conan package
conanCreateCommand = "conan create conanfile.py"
myCmd = os.popen(conanCreateCommand).read()
print (myCmd)
fullName = re.search("(.*): Calling build()",myCmd).group(1)
print ("fullName: " + fullName)

#get ref projects from textfile
f = open('refprojects.txt', 'r+')
lines = [line for line in f.readlines()]
f.close()

nameUserSplit = fullName.split("@")
nameVersionSplit = nameUserSplit[0].split("/")
packageName = nameVersionSplit[0]
packageVersion = nameVersionSplit[1]

print("packageName: " + packageName)
print("packageVersion: " + packageVersion)



#loop over projects
for line in lines:
    if "#" in line:
        print("comment detected")
    else:
        if ' ' in line:
            print("A branch for the refproject was detected")
            stringSplit = line.split(" ")
            ghOrgRepo = stringSplit[0]
            ghOrgRepo = ghOrgRepo.strip()
            ghOrg = ghOrgRepo.split("/")[0].strip()
            repoName = ghOrgRepo.split("/")[1].strip()

            repoBranch = stringSplit[1]
            repoBranch = repoBranch.strip()
        else:
            repoBranch = ''

        print("Pull or clone " + repoName + " from " + ghOrg + " with branch " + repoBranch + "\n")

        ## pull or clone of ref project
        file_path = "../" + repoName
        if os.path.exists(file_path):
            gitCommand = "git -C " + " ../" + repoName + " pull "
        else:
            gitCommand = "git clone https://github.boschdevcloud.com/" + ghOrg + "/" + repoName + ".git ../" + repoName
        print (gitCommand)
        myCmd = os.popen(gitCommand).read()
        print(myCmd)

        # switch to branch
        if repoBranch:
            switchCommand = "git -C " + " ../" + repoName + " switch " + repoBranch
            print (switchCommand)
            myCmd = os.popen(switchCommand).read()
            print(myCmd)


        ## replace component
        # read conanfile.txt and write modified conanfile_mod.txt
        dir_list = os.listdir(file_path)
        for dir in dir_list:
            if os.path.exists(file_path + '/' + dir + '/conanfile.txt'):
                with open(r'../'+ repoName + '/' + dir + '/conanfile.txt', 'r') as file:
                    data = file.read()
                    searchExpression = packageName + "/(.*)"
                    result = re.sub(searchExpression, fullName, data)

                # Opening our text file in write only
                # mode to write the replaced content
                with open(r'../'+ repoName + '/' + dir + '/conanfile_mod.txt', 'w') as file:
                    # Writing the replaced data in our
                    # text file
                    file.write(result)

                # Printing Text replaced
                print(result)
                ## conan install
                conanInstallCommand = "conan install " + file_path + '/' + dir + "/conanfile_mod.txt -if " + file_path + '/' + dir

                myCmd = os.popen(conanInstallCommand).read()
                print(myCmd)

        ## build
        currentWorkingDirectory = os.getcwd()
        # remove component Repo name and replace with project repo name
        print ( currentWorkingDirectory)
        path = currentWorkingDirectory.split("\\")
        print ( path)
        path.pop()
        seperator = "/"
        workingDir = seperator.join(path)
        workingDir = workingDir + "/" + repoName
        print ( "\n\nstart build in " + workingDir)

    ## add to report

    # publish report