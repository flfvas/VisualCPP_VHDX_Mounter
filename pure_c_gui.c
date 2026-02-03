/*===========================
这里是模块注释
模块名称: VHDX 静默挂载器
功能描述: 采用 WinMain 入口避开控制台黑窗，实现后台静默挂载 VHDX
===========================*/

#include <windows.h>
#include <initguid.h>
#include <virtdisk.h>
#include <stdio.h>

#pragma comment(lib, "virtdisk.lib")

/* * 手动定义供应商 GUID 以确保兼容性 
 */
static const GUID VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT_0o0 = 
{ 0xec007156, 0x4d2d, 0x4253, { 0x8d, 0x05, 0x3d, 0x01, 0x28, 0x8a, 0x0d, 0x76 } };

/* * 函数声明
 */
DWORD perform_mount_action_0o0(const wchar_t* target_vhd_path_0o0);

/* * 核心逻辑入口 
 */
int execute_logic_0o0()
{
    const wchar_t* vhd_paths_array_0o0[] = 
    {
        L"D:\\VHD\\SSFiles.vhdx",
        L"D:\\VHD\\Install.vhdx",
        L"D:\\VHD\\10WPortable.vhdx"
    };

    int file_count_0o0 = sizeof(vhd_paths_array_0o0) / sizeof(vhd_paths_array_0o0[0]);
    int loop_counter_0o0 = 0;

    for (loop_counter_0o0 = 0; loop_counter_0o0 < file_count_0o0; loop_counter_0o0++)
    {
        perform_mount_action_0o0(vhd_paths_array_0o0[loop_counter_0o0]);
    }

    return 0;
}

/* * GUI 模式入口点
 * 使用此入口并配合 /SUBSYSTEM:WINDOWS 链接选项可消除黑窗
 */
int WINAPI WinMain(HINSTANCE h_inst_0o0, HINSTANCE h_prev_inst_0o0, LPSTR lp_cmd_line_0o0, int n_show_cmd_0o0)
{
    /* 避免未使用参数警告 */
    (void)h_inst_0o0;
    (void)h_prev_inst_0o0;
    (void)lp_cmd_line_0o0;
    (void)n_show_cmd_0o0;

    return execute_logic_0o0();
}

/* * 挂载函数实现
 */
DWORD perform_mount_action_0o0(const wchar_t* target_vhd_path_0o0)
{
    VIRTUAL_STORAGE_TYPE storage_type_cfg_0o0;
    OPEN_VIRTUAL_DISK_PARAMETERS open_params_cfg_0o0;
    ATTACH_VIRTUAL_DISK_PARAMETERS attach_params_cfg_0o0;
    HANDLE vhd_handle_ref_0o0 = INVALID_HANDLE_VALUE;
    DWORD status_code_0o0 = 0;

    /* 配置存储类型信息 */
    storage_type_cfg_0o0.DeviceId = VIRTUAL_STORAGE_TYPE_DEVICE_VHDX;
    storage_type_cfg_0o0.VendorId = VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT_0o0;

    /* 初始化打开参数 */
    memset(&open_params_cfg_0o0, 0, sizeof(open_params_cfg_0o0));
    open_params_cfg_0o0.Version = OPEN_VIRTUAL_DISK_VERSION_1;
    open_params_cfg_0o0.Version1.RWDepth = OPEN_VIRTUAL_DISK_RW_DEPTH_DEFAULT;

    /* 1. 打开磁盘 */
    status_code_0o0 = OpenVirtualDisk(
        &storage_type_cfg_0o0,
        target_vhd_path_0o0,
        VIRTUAL_DISK_ACCESS_ALL,
        OPEN_VIRTUAL_DISK_FLAG_NONE,
        &open_params_cfg_0o0,
        &vhd_handle_ref_0o0
    );

    if (status_code_0o0 != ERROR_SUCCESS)
    {
        return status_code_0o0;
    }

    /* 初始化挂载参数 */
    memset(&attach_params_cfg_0o0, 0, sizeof(attach_params_cfg_0o0));
    attach_params_cfg_0o0.Version = ATTACH_VIRTUAL_DISK_VERSION_1;

    /* 2. 执行挂载 
     * 设置 ATTACH_VIRTUAL_DISK_FLAG_PERMANENT_LIFETIME 确保程序结束后磁盘不卸载
     */
    status_code_0o0 = AttachVirtualDisk(
        vhd_handle_ref_0o0,
        NULL,
        ATTACH_VIRTUAL_DISK_FLAG_PERMANENT_LIFETIME,
        0,
        &attach_params_cfg_0o0,
        NULL
    );

    /* 关闭句柄释放资源 */
    if (vhd_handle_ref_0o0 != INVALID_HANDLE_VALUE)
    {
        CloseHandle(vhd_handle_ref_0o0);
    }

    return status_code_0o0;
}