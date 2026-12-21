# Puts a "Media Player Queue" shortcut on the desktop: it runs PlayQueue.exe,
# which opens the new Media Player on its Play queue page (with the Media
# Player DSP mod installed). Pin it to the taskbar from its right-click menu.
$exe  = Join-Path $PSScriptRoot 'PlayQueue.exe'
$ico  = Join-Path $PSScriptRoot 'MediaPlayer.ico'
$desk = [Environment]::GetFolderPath('Desktop')
$lnk  = Join-Path $desk 'Media Player Queue.lnk'
$sh = New-Object -ComObject WScript.Shell
$s = $sh.CreateShortcut($lnk)
$s.TargetPath = $exe
$s.WorkingDirectory = $PSScriptRoot
$s.IconLocation = "$ico,0"
$s.Description = 'Open Media Player on its Play queue'
$s.Save()
$lnk
