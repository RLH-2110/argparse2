import os
import sys

todoPaths = [ os.path.abspath(os.path.join(os.path.dirname(__file__), "..")) ];
hits = 0;
currentPath = "";
ignoreGit = False;

def strict_whitelist(str):
    for char in str:
        if (char < '0' and char != '-'):
            return False;
        if (char > '9' and char < 'A'):
            return False;
        if (char > 'Z' and char < 'a' and char != "_"):
            return False;
        if (char > 'z'):
            return False;

    return True;

if len(sys.argv) > 1: 

    if sys.argv[1].lower() == "-ignore-git" or sys.argv[1].lower() == "-i":
        ignoreGit = True;

print("Checking if filenames are in the 8.3 format used by DOS...\n");

while (len(todoPaths) > 0):
    
 

    if os.path.isdir(todoPaths[0]):
        currentPath = todoPaths[0];

    name = os.path.split(todoPaths[0])[1].split(".")
    
    # print("--------------------------------");
    # print("name: {0}".format(name));
    # print("current path: {0}".format(currentPath));

    if (ignoreGit == True and os.path.split(todoPaths[0])[1] == ".git"):
        print("ignoring incomplient .git ...");
        todoPaths.pop(0);
        continue;

    if (ignoreGit == True and os.path.split(todoPaths[0])[1] == ".gitignore"):
        print("ignoring incomplient .gitignore ...");
        todoPaths.pop(0);
        continue;

    if len(name[0]) > 8 or len(name[0]) == 0 or len(name) > 2:
        print("{0} is not a valid filename in DOS!"
                                     .format(os.path.split(todoPaths[0])[1]));

        hits = hits + 1
    else:
        if len(name) == 2:
            if len(name[1]) > 3:
                print("{0} is not a valid filename in DOS!"
                                     .format(os.path.split(todoPaths[0])[1]));

                hits = hits + 1
            else:
                if (strict_whitelist(name[0]) == False):
                    print("{0} fails on the 0-9 A-Z a-z whitelist!"
                                     .format(os.path.split(todoPaths[0])[1]));
                    hits = hits + 1
                else:
                    if (strict_whitelist(name[1]) == False):
                        print("{0} fails on the 0-9 A-Z a-z whitelist!"
                                     .format(os.path.split(todoPaths[0])[1]));
                        hits = hits + 1
    
    if os.path.isdir(todoPaths[0]):
        #print ("{0} is a directory".format(todoPaths[0]));
        
        newDirs = os.listdir(currentPath);
        
        i = 0;
        while (i < len(newDirs)):
            newDirs[i] = os.path.join(currentPath, newDirs[i]);
            i = i + 1
            
        # print("newDirs: {0}\n".format(newDirs));
        todoPaths.extend(newDirs); # append the result of the file
    
    todoPaths.pop(0);

if (hits == 0):
    print("All files and dirs are compatible with MS-DOS!\n");
    sys.exit(0);
else:
    print("\n{0} files and dirs are not compatible with MS-DOS\n".format(hits));
    sys.exit(1);
