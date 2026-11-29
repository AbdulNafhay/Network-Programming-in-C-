# Bonus demonstration for Computer Networks Assignment 1.
# This script targets ONLY the local computer (127.0.0.1).
# Start the assignment web_server on port 8080 before running this script.
# Keep this test local and controlled; do not change the target to a public host.
param(
    [ValidateRange(1, 5000)]
    [int]$MaxConnections = 5000,
    [ValidateRange(1, 65535)]
    [int]$Port = 8080
)
$Target = "127.0.0.1"
$Connections = [System.Collections.Generic.List[System.Net.Sockets.TcpClient]]::new()
$Failures = 0
Write-Host ("Local test target: {0}:{1}" -f $Target, $Port)
Write-Host "Attempt limit: $MaxConnections"
Write-Host "This test opens connections without sending HTTP requests."
Write-Host "Press Enter after observing the server to release the connections."
try {
    for ($i = 1; $i -le $MaxConnections; $i++) {
        $client = [System.Net.Sockets.TcpClient]::new()
        try {
            $client.Connect($Target, $Port)
            $Connections.Add($client)
            if (($i % 25) -eq 0) {
                Write-Host "Connected and held open: $i"
            }
        }
        catch {
            $client.Dispose()
            $Failures++
            Write-Host ("Connection attempt {0} failed: {1}" -f $i, $_.Exception.Message)
            break
        }
    }
    Write-Host ""
    Write-Host "Connections held open: $($Connections.Count)"
    Write-Host "Failed connection attempts: $Failures"
    Write-Host "Check the web-server terminal for request timeouts, 400 responses,"
    Write-Host "and whether new local clients can still connect."
    [void](Read-Host "Press Enter to close all held connections")
}
finally {
    foreach ($client in $Connections) {
        $client.Dispose()
    }
    Write-Host "Closed $($Connections.Count) held local connections."
}
