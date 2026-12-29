@echo off
title Flash STM32F103C8T6 Blue Pill (Debug/fan_control.elf)
set OPENOCD="C:\ST\STM32CubeIDE_2.2.0\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.externaltools.openocd.win32_2.4.500.202604080855\tools\bin\openocd.exe"
set SCRIPTS="C:\ST\STM32CubeIDE_2.2.0\STM32CubeIDE\plugins\com.st.stm32cube.ide.mcu.debug.openocd_2.3.400.202606220929\resources\openocd\st_scripts"
echo Flashing Debug/fan_control.elf to STM32F103C8T6 ...
echo (Close start_openocd.bat first if it is running!)
echo.
%OPENOCD% -s %SCRIPTS% -f "%~dp0openocd_bluepill.cfg" -c "program Debug/fan_control.elf verify reset exit"
pause
