/*===========================
这里是模块注释
模块名称: VHDX 自动挂载工具 (纯C语言版)
功能描述: 挂载指定的三个 VHDX 虚拟磁盘文件
注意事项: 必须以管理员权限运行，否则会返回错误代码 5
===========================*/

#ifndef UNICODE
#define UNICODE
#endif

#ifndef _UNICODE
#define _UNICODE
#endif

/* 指定目标系统为 Windows 8 或更高以支持 VHDX */
#define _WIN32_WINNT 0x0602 

#include <windows.h>
#include <virtdisk.h>
#include <stdio.h>
#include <tchar.h>

/* 显式链接虚拟磁盘库 */
#pragma comment(lib, "virtdisk.lib")

/* * 手动定义微软虚拟存储供应商 GUID 
 * 解决部分编译器环境下无法解析外部符号 VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT 的问题
 */
static const GUID VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT_0o0 = 
    { 0xec007156, 0x4d2d, 0x4253, { 0x8d, 0x05, 0x3d, 0x01, 0x28, 0x8a, 0x0d, 0x76 } };

/* * 函数声明
 * 详细参数说明见配套的 Markdown 文档
 */
DWORD mount_vhd_operation_0o0(const wchar_t* vhd_file_path_0o0);

int main()
{
    /* 设置控制台输出编码为系统默认，防止中文乱码 */
    system("chcp 65001 > nul");

    /* 定义需要挂载的 VHDX 文件路径列表 */
    const wchar_t* vhd_list_0o0[] = 
    {
        L"D:\\VHD\\SSFiles.vhdx",
        L"D:\\VHD\\Install.vhdx",
        L"D:\\VHD\\10WPortable.vhdx"
    };

    /* 计算待处理的文件总数 */
    int total_files_0o0 = sizeof(vhd_list_0o0) / sizeof(vhd_list_0o0[0]);
    int current_index_0o0 = 0;

    printf("Starting VHDX Mount Process...\n");
    printf("------------------------------------\n");

    /* 遍历路径数组执行挂载操作 */
    for (current_index_0o0 = 0; current_index_0o0 < total_files_0o0; current_index_0o0++)
    {
        wprintf(L"正在挂载文件: %s\n", vhd_list_0o0[current_index_0o0]);

        /* 执行挂载函数 */
        DWORD status_result_0o0 = mount_vhd_operation_0o0(vhd_list_0o0[current_index_0o0]);

        if (status_result_0o0 == ERROR_SUCCESS)
        {
            printf("状态: 成功挂载。\n\n");
        }
        else
        {
            /* 如果报错 5，通常意味着没有管理员权限 */
            printf("状态: 失败。错误代码: %lu\n", status_result_0o0);
            if (status_result_0o0 == ERROR_ACCESS_DENIED)
            {
                printf("提示: 请尝试以“管理员身份”运行此程序。\n");
            }
            printf("\n");
        }
    }

    printf("所有任务执行完毕。按回车键退出...");
    getchar();

    return 0;
}

/* * 挂载虚拟磁盘的具体实现函数
 */
DWORD mount_vhd_operation_0o0(const wchar_t* vhd_file_path_0o0)
{
    /* 虚拟磁盘存储类型结构体 */
    VIRTUAL_STORAGE_TYPE storage_type_info_0o0;
    
    /* 打开磁盘的参数结构体 */
    OPEN_VIRTUAL_DISK_PARAMETERS open_params_0o0;
    
    /* 附加（挂载）磁盘的参数结构体 */
    ATTACH_VIRTUAL_DISK_PARAMETERS attach_params_0o0;
    
    /* 虚拟磁盘句柄 */
    HANDLE vhd_handle_obj_0o0 = INVALID_HANDLE_VALUE;
    
    /* 函数执行状态返回值 */
    DWORD api_return_val_0o0 = 0;

    /* 配置存储类型信息 */
    storage_type_info_0o0.DeviceId = VIRTUAL_STORAGE_TYPE_DEVICE_VHDX;
    storage_type_info_0o0.VendorId = VIRTUAL_STORAGE_TYPE_VENDOR_MICROSOFT_0o0;

    /* 初始化打开参数 */
    memset(&open_params_0o0, 0, sizeof(open_params_0o0));
    open_params_0o0.Version = OPEN_VIRTUAL_DISK_VERSION_1;
    open_params_0o0.Version1.RWDepth = OPEN_VIRTUAL_DISK_RW_DEPTH_DEFAULT;

    /* 第一步：打开虚拟磁盘文件 */
    api_return_val_0o0 = OpenVirtualDisk(
        &storage_type_info_0o0,
        vhd_file_path_0o0,
        VIRTUAL_DISK_ACCESS_ALL, 
        OPEN_VIRTUAL_DISK_FLAG_NONE,
        &open_params_0o0,
        &vhd_handle_obj_0o0
    );

    /* 检查打开是否成功 */
    if (api_return_val_0o0 != ERROR_SUCCESS)
    {
        return api_return_val_0o0;
    }

    /* 初始化挂载参数 */
    memset(&attach_params_0o0, 0, sizeof(attach_params_0o0));
    attach_params_0o0.Version = ATTACH_VIRTUAL_DISK_VERSION_1;

    /* * 第二步：挂载虚拟磁盘 
     * ATTACH_VIRTUAL_DISK_FLAG_PERMANENT_LIFETIME 确保程序退出后磁盘依然保持挂载
     */
    api_return_val_0o0 = AttachVirtualDisk(
        vhd_handle_obj_0o0,
        NULL, 
        ATTACH_VIRTUAL_DISK_FLAG_PERMANENT_LIFETIME, 
        0, 
        &attach_params_0o0,
        NULL
    );

    /* * 无论挂载是否成功，都需要关闭文件句柄 
     * 由于设置了永久生命周期标志，关闭句柄并不会导致磁盘脱离挂载
     */
    if (vhd_handle_obj_0o0 != INVALID_HANDLE_VALUE)
    {
        CloseHandle(vhd_handle_obj_0o0);
    }

    return api_return_val_0o0;
}