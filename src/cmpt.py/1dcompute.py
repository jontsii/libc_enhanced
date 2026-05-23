import array
from ctypes import cdll, c_int, c_float, byref, CDLL, CFUNCTYPE, Structure

class ndvector_t(Structure):
    _fields_ = [("data", Structure),
                ("dimensions", c_int),
                ("len", c_int),
                ("type"), c_int]
    

lib = cdll.LoadLibrary("libc_enhanced.dll")

type_enum_dict = {"<class 'int'>": 1, "<class 'float'>": 3, "<class 'str'>": 7}

def add(arr1: list, arr2: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    _arr2 = array.array('i', arr2)
    lib.add(_arr1, _arr2, type_enum_dict[t], len(arr1), use_gpu)


def subtract(arr1: list, arr2: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    _arr2 = array.array('i', arr2)
    lib.subtract(_arr1, _arr2, type_enum_dict[t], len(arr1), use_gpu)


def multiply(arr1: list, arr2: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    _arr2 = array.array('i', arr2)
    lib.multply(_arr1, _arr2, type_enum_dict[t], len(arr1), use_gpu)


def divide(arr1: list, arr2: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    _arr2 = array.array('i', arr2)
    lib.divide(_arr1, _arr2, type_enum_dict[t], len(arr1), use_gpu)


def power(arr1: list, arr2: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    _arr2 = array.array('i', arr2)
    lib.power(_arr1, _arr2, type_enum_dict[t], len(arr1), use_gpu)


def square_root(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.square_root(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def logarithmic(arr1: list, base: int, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.logarithmic(_arr1, base, type_enum_dict[t], len(arr1), use_gpu)


def exponential(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.exponential(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def sine(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.sine(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def cosine(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cosine(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def tangent(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.tangent(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def floor(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cmpt_floor(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def ceiling(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.ceiling(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def round(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cmpt_round(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def sineh(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.sineh(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def cosineh(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cosineh(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def tangenth(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.tangenth(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def arcsine(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.arcsine(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def arccosine(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.arccosine(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def arctangent(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.arctangent(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def absoulute_value(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.absolute_val(_arr1, type_enum_dict[t], len(arr1), use_gpu)


def min(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cmpt_min(_arr1, type_enum_dict[t], len(arr1))


def max(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.cmpt_max(_arr1, type_enum_dict[t], len(arr1))


def search_min(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.search_min(_arr1, type_enum_dict[t], len(arr1))


def search_max(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.search_max(_arr1, type_enum_dict[t], len(arr1))


def mean(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.mean(_arr1, type_enum_dict[t], len(arr1))


def median(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.median(_arr1, type_enum_dict[t], len(arr1))


def summary(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.summary(_arr1, type_enum_dict[t], len(arr1))


def standard_deviation(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.standard_deviation(_arr1, type_enum_dict[t], len(arr1))


def percentile(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.percentile(_arr1, type_enum_dict[t], len(arr1))


def product(arr1: list):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.product(_arr1, type_enum_dict[t], len(arr1))


def sigmoid(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.sigmoid(_arr1, type_enum_dict[t], len(arr1), use_gpu)
    

def factorial(arr1: list, use_gpu: bool):
    t = str(type(list[0]))
    _arr1 = array.array('i', arr1)
    lib.factorial(_arr1, type_enum_dict[t], len(arr1), use_gpu)

