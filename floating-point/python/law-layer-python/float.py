import numpy as np

x = 53.0

# 通常のPython float = IEEE 754 double
a = x / 100.0 * 100.0

# longdouble = x86/Linuxでは80bit拡張精度になることがある
xl = np.longdouble(53.0)
b = xl / np.longdouble(100.0) * np.longdouble(100.0)

print("float     :", repr(a))
print("int(float):", int(a))

print()

print("longdouble:", b)
print("int(longdouble):", int(b))

print()

print("longdouble → float:", float(b))
print("int(float(b))     :", int(float(b)))
