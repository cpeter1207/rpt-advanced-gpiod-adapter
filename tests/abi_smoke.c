/* Load the actual packaged descriptor; no physical hardware or network I/O. */
#include <assert.h>
#include <dlfcn.h>
#include <string.h>
#include "rptadv_gpiod_adapter.h"

int main(int argc, char **argv)
{
    assert(argc == 2);
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    assert(library);
    typedef const rptadv_gpiod_descriptor_v1 *(*descriptor_fn)(void);
    descriptor_fn descriptor = (descriptor_fn)dlsym(library, "rptadv_gpiod_adapter_descriptor_v1");
    assert(descriptor);
    const rptadv_gpiod_descriptor_v1 *api = descriptor();
    const char capability[16] = "rptadv.gpiod";
    assert(api && api->struct_size == sizeof(*api) && api->abi_version == 1);
    assert(memcmp(api->capability, capability, sizeof(capability)) == 0);
    assert(api->open && api->read && api->write && api->capabilities && api->destroy);
    assert(dlclose(library) == 0);
}
