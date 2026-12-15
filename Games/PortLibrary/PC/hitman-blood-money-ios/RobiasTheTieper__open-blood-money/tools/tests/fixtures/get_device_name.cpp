extern "C" int sprintf(char *buffer, const char *format, ...);

char *ZSysInput::GetDeviceName(int id) {
    static char szName[32];
    int count = 0;
    SysInput::ZDevice *pkDevice = GetDevice(id);
    if (!pkDevice) {
        return "Undefined";
    }
    for (int c = 0; c <= id; c++) {
        if (m_devices[c]->Type() == pkDevice->Type()) {
            count++;
        }
    }
    switch (pkDevice->Type()) {
    case SysInput::eMOUSE_TYPE:
        if (count == 1) {
            return "ms";
        }
        break;
    case SysInput::eKEYBOARD_TYPE:
        if (count == 1) {
            return "kb";
        }
        break;
    case SysInput::eGAMECONTROL_TYPE:
        if (count == 1) {
            return "gc";
        }
        sprintf(szName, "gc%i", count - 1);
        return szName;
    }
    return pkDevice->GetName();
}
