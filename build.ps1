$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"

$msbuild = & $vswhere -latest -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1

foreach ($configuration in 'Debug','Release')
{

	& $msbuild "$PSScriptRoot\Zero.slnx" "-p:Configuration=$configuration" '-p:Platform=x64' -m -nologo -v:minimal
 
	if ($LASTEXITCODE -ne 0)
	{
		Write-Host "$configuration Build Failed!"
		exit 1
	}

}

Write-Host 'All Build Complete!'
exit 0
