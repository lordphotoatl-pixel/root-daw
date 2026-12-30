# Starts Soul once more, the way a person does while another program is in front, and says whether the window that was open already comes to the front.
param([int] $id, [string] $exe)
$ErrorActionPreference = 'Stop'
. "$PSScriptRoot/front.ps1"
$second = Test-ComesUp @($id) { Start-Process -FilePath $exe -PassThru }
if (-not $second.WaitForExit(15000)) { $second.Kill(); throw 'The second one stayed open' }
"in front, and the second one ended"
