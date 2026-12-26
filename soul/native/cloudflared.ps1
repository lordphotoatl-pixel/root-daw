# Gets Cloudflare's program that makes a link to a studio on this computer: always this version, and only if it's exactly what it was when it was chosen.
param([string] $to)
$version = 'latest'; $right = ''
$from = if ($version -eq 'latest') { 'https://github.com/cloudflare/cloudflared/releases/latest/download' } else { "https://github.com/cloudflare/cloudflared/releases/download/$version" }
Invoke-WebRequest "$from/cloudflared-windows-amd64.exe" -OutFile $to
$to = (Resolve-Path $to).Path
$hash = (Get-FileHash $to -Algorithm SHA256).Hash
"$(& $to --version)  $hash  signed: $((Get-AuthenticodeSignature $to).Status) $((Get-AuthenticodeSignature $to).SignerCertificate.Subject)  $((Get-Item $to).Length) bytes"
(Invoke-RestMethod https://api.github.com/repos/cloudflare/cloudflared/releases/latest -Headers @{ Authorization = "Bearer $env:GH_TOKEN" }).assets | Where-Object name -like '*windows-amd64.exe' | Select-Object name, digest | Format-List
if ($right -and $hash -ne $right) { Remove-Item $to; throw 'That isn''t the cloudflared that was chosen' }
