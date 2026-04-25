#pragma once

class AlarmeService {
public:
  AlarmeService(const char* serverIP, int serverPort);
  void verifierStatut();
  bool estActive();

private:
  const char* _serverIP;
  int         _serverPort;
  bool        _alarmeActive = false;
};