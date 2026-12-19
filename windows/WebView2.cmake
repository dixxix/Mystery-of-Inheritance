# The first Windows configure downloads the pinned Microsoft SDK. Subsequent builds work offline.
set(RELEASE "1.0.2903.40")
set(SDK "${CMAKE_BINARY_DIR}/webview2-${RELEASE}/build/native")
if(NOT EXISTS "${SDK}/include/WebView2.h" OR NOT EXISTS "${SDK}/x64/WebView2Loader.dll")
    set(PACKAGE "${CMAKE_BINARY_DIR}/webview2-${RELEASE}.zip")
    file(DOWNLOAD
        "https://api.nuget.org/v3-flatcontainer/microsoft.web.webview2/${RELEASE}/microsoft.web.webview2.${RELEASE}.nupkg"
        "${PACKAGE}" TLS_VERIFY ON SHOW_PROGRESS
        EXPECTED_HASH SHA256=ef128016dd1e51c59178c827ed5b8aa3322c57afa8675d930f8109505542ad74)
    file(ARCHIVE_EXTRACT INPUT "${PACKAGE}" DESTINATION "${CMAKE_BINARY_DIR}/webview2-${RELEASE}")
endif()
