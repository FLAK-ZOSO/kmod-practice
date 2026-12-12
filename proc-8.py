#!/usr/bin/env python3
import hashlib

binary_string = b"string"
f = open("/proc/hasher8", "r+b")
f.write(binary_string)
f.seek(0)
proc_8_output = f.read().decode()
print(proc_8_output)
hashlib_output = hashlib.sha512(binary_string).digest().hex() + '\n'
print(hashlib_output)
assert hashlib_output == proc_8_output
