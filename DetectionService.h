#pragma once

class DetectionService {
public:
  DetectionService(const char* serverIP, int serverPort);
  void envoyerDetection();

private:
  const char* _serverIP;
  int         _serverPort;
};