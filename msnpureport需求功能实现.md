1. 现在要增加一个功能实现，msnpureport通过config --set只能是root用户，可以参考msnpureprot report一样的权限判断
2. mmpa_api.h已经引入unistd.h，还有必要引入吗
3. 在test/ut/msnpureport目录下，请把补充的代码的UT补充下

STATIC bool IsHaveRootPermission(void)
{
#if (OS_TYPE == LINUX)
    return geteuid() == 0;
#else
    return false;
#endif
}

// Check root permission for CONFIG_SET operation
if (argInfo->cmdType == CONFIG_SET) {
    if (!IsHaveRootPermission()) {
        SELF_LOG_ERROR("Not have permission to set configurations.");
        MSNPU_PRINT_ERROR("Not have permission to set configurations.");
        return EN_ERROR;
    }
}

TEST_F(MsnpureportUtest, MsnConfigSetRootPermission)
{
    // Test CONFIG_SET without root permission
    ArgInfo argInfo = {CONFIG_SET, (uint32_t)ICACHE_RANGE, 0, 0, 0, -1, false, {0}};
    std::string value("1234");
    memcpy_s(argInfo.value, MAX_VALUE_STR_LEN, value.c_str(), value.size());
    argInfo.valueLen = value.size() + 1;

    // Mock IsHaveRootPermission to return false (not root user)
    MOCKER(geteuid).stubs().will(returnValue(1000)); // non-root user
    EXPECT_EQ(EN_ERROR, MsnConfig(&argInfo));

    GlobalMockObject::reset();
    // Mock IsHaveRootPermission to return true (root user)
    MOCKER(geteuid).stubs().will(returnValue(0)); // root user
    MOCKER(AdxDevCommShortLink).stubs().will(invoke(AdxDevCommShortLinkStub));
    EXPECT_EQ(EN_OK, MsnConfig(&argInfo));
}

TEST_F(MsnpureportUtest, MsnConfigGetNoPermissionCheck)
{
    // Test CONFIG_GET does not require root permission
    ArgInfo argInfo = {CONFIG_GET, 0, 0, 0, 0, -1, false, {0}};
    
    // Mock as non-root user
    MOCKER(geteuid).stubs().will(returnValue(1000));
    MOCKER(AdxDevCommShortLink).stubs().will(invoke(AdxDevCommShortLinkStub));
    
    // CONFIG_GET should succeed even without root permission
    EXPECT_EQ(EN_OK, MsnConfig(&argInfo));
}