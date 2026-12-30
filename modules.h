#pragma once
#include <Arduino.h>

enum class ModuleId {
  WifiScan,
  BleScan,
  SubGhzExt,
  IrExt,
  NfcExt,
  SdScripts,
  Count
};

struct ModuleInfo {
  ModuleId id;
  const char* name;
  const char* status;
};

void initModules();
const ModuleInfo& getModule(int index);
int getModuleCount();
String runModuleAction(int index);
