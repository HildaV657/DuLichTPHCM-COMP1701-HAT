# Chay 1 lan de tao anh ban do bando.bmp (khong can hoc file nay)
Add-Type -AssemblyName System.Drawing
[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12
$gocX = 6680191
$gocY = 3941262
$anh = New-Object System.Drawing.Bitmap 760, 700
$ve = [System.Drawing.Graphics]::FromImage($anh)
$tam = Join-Path $PSScriptRoot "manh.png"
for ($x = [math]::Floor($gocX / 256); $x * 256 -lt $gocX + 760; $x++) {
    for ($y = [math]::Floor($gocY / 256); $y * 256 -lt $gocY + 700; $y++) {
        Invoke-WebRequest "https://tile.openstreetmap.org/15/$x/$y.png" -OutFile $tam -UserAgent "DoAnLyThuyetDoThi/1.0" -UseBasicParsing -ErrorAction Stop
        $manh = [System.Drawing.Image]::FromFile($tam)
        $ve.DrawImage($manh, [int]($x * 256 - $gocX), [int]($y * 256 - $gocY), 256, 256)
        $manh.Dispose()
    }
}
$chu = New-Object System.Drawing.Font "Arial", 8
$ve.FillRectangle([System.Drawing.Brushes]::White, 570, 684, 190, 16)
$ve.DrawString("(c) OpenStreetMap contributors", $chu, [System.Drawing.Brushes]::Black, 575, 685)
$anh.Save((Join-Path $PSScriptRoot "bando.bmp"), [System.Drawing.Imaging.ImageFormat]::Bmp)
$ve.Dispose(); $anh.Dispose()
Remove-Item $tam
Write-Host "Da tao bando.bmp"

# ---- Tai du lieu duong pho (duongpho.osm) tu OpenStreetMap, phu dung vung ban do ----
$truyVan = '[out:xml][timeout:90];way["highway"~"^(trunk|primary|secondary|tertiary|unclassified|residential|living_street|trunk_link|primary_link|secondary_link|tertiary_link)$"](10.762,106.680,10.798,106.718);(._;>;);out body;'
$file = Join-Path $PSScriptRoot "duongpho.osm"
$mayChu = @("https://overpass.private.coffee/api/interpreter",
            "https://maps.vk.com/osm/tools/overpass/api/interpreter",
            "https://overpass-api.de/api/interpreter")
$xong = $false
foreach ($m in $mayChu) {
    if ($xong) { break }
    try {
        Write-Host "Dang tai duong pho tu $m ..."
        Invoke-WebRequest ($m + "?data=" + [uri]::EscapeDataString($truyVan)) -OutFile $file -UserAgent "DoAnLyThuyetDoThi/1.0" -UseBasicParsing -ErrorAction Stop
        if ((Select-String -Path $file -Pattern "<way " -Quiet) -and (Select-String -Path $file -Pattern "</osm>" -Quiet)) { $xong = $true }
    } catch {
        Write-Host "Loi: $($_.Exception.Message)"
    }
}
if ($xong) { Write-Host "Da tao duongpho.osm" }
else { Write-Host "Khong tai duoc duong pho. Xem huong dan tai bang tay trong HUONGDAN.md" }
