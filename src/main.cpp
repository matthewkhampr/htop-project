#include <iostream>
#include <mach/mach.h>
#include <mach/host_info.h>

int main() {
    vm_statistics64_data_t vm_stats{};

    mach_msg_type_number_t count =
        HOST_VM_INFO64_COUNT;

    kern_return_t result = host_statistics64(mach_host_self(),
        HOST_VM_INFO64,
        reinterpret_cast<host_info64_t>(&vm_stats),
        &count);
    if (result != KERN_SUCCESS) {
        std::cerr << "Error occurred while fetching VM statistics." << std::endl;
        return 1;
    }
    std::cout << "Free: " <<  vm_stats.free_count * vm_page_size / (1024 * 1024) << " MB\n";
    std::cout << "Active: " << vm_stats.active_count * vm_page_size / (1024 * 1024) << " MB\n";
    std::cout << "Inactive: " << vm_stats.inactive_count * vm_page_size / (1024 * 1024) << " MB\n";
    std::cout << "Wired: " << vm_stats.wire_count * vm_page_size / (1024 * 1024) << " MB\n";
    std::cout << "Speculative: " << vm_stats.speculative_count * vm_page_size / (1024 * 1024) << " MB\n";
    std::cout << "Compressed: " << vm_stats.compressor_page_count * vm_page_size / (1024 * 1024) << " MB\n";
    return 0;
}