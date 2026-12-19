files = [
    "src/venus/vkr_device_memory.c",
    "src/venus/vkr_context.c",
    "vtest/vtest_renderer.c",
]

for f in files:
    s = open(f).read()
    n = s.count("AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN")
    s = s.replace("AHARDWAREBUFFER_USAGE_CPU_READ_OFTEN",
                  "AHARDWAREBUFFER_USAGE_CPU_READ_RARELY")
    n2 = s.count("AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN")
    s = s.replace("AHARDWAREBUFFER_USAGE_CPU_WRITE_OFTEN",
                  "AHARDWAREBUFFER_USAGE_CPU_WRITE_RARELY")
    open(f, "w").write(s)
    print(f, "read:", n, "write:", n2)
