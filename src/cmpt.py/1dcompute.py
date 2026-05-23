import os
import array
from ctypes import cdll, c_int, c_float, byref, CDLL, CFUNCTYPE

lib = cdll.LoadLibrary("libc_enhanced.dll")

def add(arr1: list, arr2: list):
    if str(type(list[0])) == "<class 'int'>":
        _arr1 = array.array('i', arr1)
        _arr2 = array.array('i', arr2)
        lib.add(_arr1, _arr2, 1, len(arr1))
        return
    
    

