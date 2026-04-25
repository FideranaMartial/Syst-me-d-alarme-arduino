#pragma once

class WifiService {
public:
  void connect(const char* ssid, const char* password);
  bool isConnected();
};