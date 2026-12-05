# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Chris Abidin, Andrew LaMora
# Created on: 2004-04-30
#
# Copyright (c) 2004-2025 Johns Hopkins University

# ireWorkspace.py
""" 
This module initializes the IRE workspace.

This module should not be directly loaded or called.
See ireMain.py
"""

import sys
if sys.version_info.major == 2:
    import cPickle as pickle
else:
    import pickle

class NoOutput:
    def write(self, String):
        pass

def IsPicklable(Object):
    try:
        pickle.dump(Object, NoOutput())
    except Exception as error: #pickle.PicklingError, error:
        return False
    return True

#------------------------------------------------------
# SaveWorkspaceToFile
#
# Save workspace variables and statements to a file
#------------------------------------------------------
def SaveWorkspaceToFile(ObjectDictionary, File):
    Workspace = {}
    for ObjectName in ObjectDictionary:
        if IsPicklable(ObjectDictionary[ObjectName]):
            Workspace.update({ObjectName:ObjectDictionary[ObjectName]})
    pickle.dump(Workspace,File)

#------------------------------------------------------
# LoadWorkspaceFile
#
# Load workspace variables and statements from a file
#------------------------------------------------------
def LoadWorkspaceFile(ObjectDictionary, File):
    Workspace = pickle.load(File)
    for Variable in Workspace:
        ObjectDictionary[Variable] = Workspace[Variable]

#------------------------------------------------------
# main()
#
# Load the workspace, parse the serialized file for
# variables and load them into the variable list.

def main():
    v1 = 1234
    v2 = 'string'
    print('v1 = ', v1, '\nv2 = ', v2)
    SaveWorkspaceToFile(vars(), open('workspace','w'))
    v1 = v2 = None
    print('v1 = ', v1, '\nv2 = ', v2)
    LoadFile(open('workspace'))
    Workspace = pickle.load(open('workspace', 'rb'))
    for Variable in Workspace:
        exec(Variable + " = Workspace['" + Variable + "']")
    print('v1 = ', v1, '\nv2 = ', v2)

if __name__ == "__main__":
    sys.modules['ireWorkspace'] = sys.modules['__main__']
    main()
    
