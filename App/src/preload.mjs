import { contextBridge, ipcRenderer } from "electron";

console.log('preload script is executing!');

contextBridge.exposeInMainWorld('electronAPI', {
    onUpdateQuaternion: (callback) => ipcRenderer.on('update-quaternion', (_event, value) => callback(value)),
    sendCommand: (cmd) => ipcRenderer.send('send-command', cmd),
    restartPCClient: () => ipcRenderer.send('restart-pc-client')
});