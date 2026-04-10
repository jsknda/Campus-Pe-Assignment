description = [[
Retrieves HTTP server information including:
- Server header
- HTTP status code
- Page title
]]

author = "Your Name"
license = "Same as Nmap"
categories = {"default", "safe"}

-- Load required libraries
local http = require "http"
local shortport = require "shortport"

-- Run only on HTTP ports
portrule = shortport.port_or_service({80, 8080}, {"http"})

action = function(host, port)
    local response = http.get(host, port, "/")

    if not response then
        return "No response received"
    end

    local result = ""

    -- Extract HTTP status code
    result = result .. "Status Code: " .. (response.status or "N/A") .. "\n"

    -- Extract Server header
    local server = response.header["server"] or "N/A"
    result = result .. "Server: " .. server .. "\n"

    -- Extract Page Title
    local title = "N/A"
    if response.body then
        title = response.body:match("<title>(.-)</title>") or "N/A"
    end
    result = result .. "Title: " .. title

    return result
end
