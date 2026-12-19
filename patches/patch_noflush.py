p = "vtest/vtest_renderer.c"
s = open(p).read()

start = s.index("void\nvtest_ahb_flush(void)\n{")
end = s.index("void\nvtest_ahb_unregister(uint32_t res_id)")
old = s[start:end]

new = """void
vtest_ahb_flush(void)
{
   /* AHB CPU mappings use CPU_*_RARELY usage, which gralloc maps uncached,
    * so CPU writes are already visible to the GPU without cache maintenance.
    */
   vtest_ahb_flush_calls++;
}

"""
s = s[:start] + new + s[end:]
open(p, "w").write(s)
print("flush disabled, kept counter")
