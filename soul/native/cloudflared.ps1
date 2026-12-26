# Gets Cloudflare's program that makes a link to a studio on this computer: always this version, and only if it's exactly what it was when it was chosen.
param([string] $to)
$version = '2026.12.2'; $right = '6957105ACAF646BD45A85F651057BDE93738A7124DC41D6324F8ABFE530A7264'
Invoke-WebRequest "https://github.com/cloudflare/cloudflared/releases/download/$version/cloudflared-windows-amd64.exe" -OutFile $to
if ((Get-FileHash $to -Algorithm SHA256).Hash -ne $right) { Remove-Item $to; throw 'That isn''t the cloudflared that was chosen' }
"cloudflared $version, signed by Cloudflare: $((Get-AuthenticodeSignature $to).Status)"
