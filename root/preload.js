const { contextBridge, ipcRenderer } = require('electron');

contextBridge.exposeInMainWorld('serial', {
  onData: (callback) => ipcRenderer.on('serial-data', (_, data) => callback(data))
});
