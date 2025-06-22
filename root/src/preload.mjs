import { contextBridge, ipcRenderer } from "electron";

console.log('preload script is executing!');

contextBridge.exposeInMainWorld('electronAPI', {
    onUpdateQuaternion: (callback) => ipcRenderer.on('update-quaternion', (_event, value) => callback(value)),
    quaternionValue: (value) => ipcRenderer.send('quaternion-value', value),
    sendCommand: (cmd) => ipcRenderer.send('send-command', cmd),
});