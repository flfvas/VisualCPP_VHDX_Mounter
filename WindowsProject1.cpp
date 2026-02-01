#include <windows.h>
#include <initguid.h> // 必须放在这里
#include <virtdisk.h>
#include <iostream>

#pragma comment(lib, "virtdisk.lib")

int main() {
    VIRTUAL_STORAGE_TYPE storageType = {
        VIRTUAL_STORAGE_TYPE_DEVICE_VHDX,
        VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT
    };

    OPEN_VIRTUAL_DISK_PARAMETERS openParams = {};
    openParams.Version = OPEN_VIRTUAL_DISK_VERSION_1;

    ATTACH_VIRTUAL_DISK_PARAMETERS attachParams = {};
    attachParams.Version = ATTACH_VIRTUAL_DISK_VERSION_1;

    HANDLE vhdHandle;
    DWORD result;

    // 打开 VHDX 文件
    result = OpenVirtualDisk(
        &storageType,
        L"D:\\VHDBIG\\2000GB.vhdx",
        VIRTUAL_DISK_ACCESS_ALL,
        OPEN_VIRTUAL_DISK_FLAG_NONE,
        &openParams,
        &vhdHandle
    );

    if (result != ERROR_SUCCESS) {
        std::cerr << "打开 VHDX 失败，错误代码: " << result << std::endl;
        return 1;
    }

    // 挂载 VHDX
    result = AttachVirtualDisk(
        vhdHandle,
        NULL,
        ATTACH_VIRTUAL_DISK_FLAG_PERMANENT_LIFETIME,
        0,
        &attachParams,
        NULL
    );

    if (result != ERROR_SUCCESS) {
        std::cerr << "挂载 VHDX 失败，错误代码: " << result << std::endl;
        CloseHandle(vhdHandle);
        return 1;
    }

    std::cout << "VHDX 挂载成功！" << std::endl;

    // 注意：不要立即关闭句柄，否则会卸载虚拟磁盘
    // CloseHandle(vhdHandle);

    return 0;
}

// 如果工程是 Windows 子系统 (默认需要 WinMain)，但你想保留使用 `main()`，
// 可以在本文件提供一个简单的 WinMain 入口点，将控制权交给 `main()`。
// 这样可以在不更改工程设置的情况下解决 “无法解析的外部符号 WinMain” 链接错误。
#ifdef _WIN32
INT WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ INT nShowCmd)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nShowCmd);
    return main();
}
#endif