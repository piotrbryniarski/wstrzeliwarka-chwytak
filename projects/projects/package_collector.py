import os
import shutil

if os.path.exists('package.7z'):
    os.remove('package.7z')

if os.path.exists('package'):
    shutil.rmtree('package')
	
os.mkdir('package')

shutil.copy('bootloader\\bootloader\\Release\\bootloader.hex', 'package')
shutil.copy('inserter\\inserter\\Release\\inserter.hex', 'package')
shutil.copy('PC_Interface\\PC_Interface\\bin\\Debug\\hex2bin.exe', 'package\\hex2bin.exe.to_be_deleted')
shutil.copy('PC_Interface\\PC_Interface\\bin\\Debug\\PC_Interface.exe', 'package\\PC_Interface.exe.to_be_deleted')
shutil.copy('Android_Interface\\app\\build\\outputs\\apk\\app-debug.apk', 'package\\Android_Interface.apk')
shutil.copy('..\\opis\\opis.pdf', 'package\\opis.pdf')


os.system('7z a -r package package\\*')

if os.path.exists('package'):
    shutil.rmtree('package')