
let count = 0
let last = performance.now();
const dataRateCounter = document.getElementById('data-rate-counter');
dataRateCounter.textContent = "Rate: 0.00 updates/sec"

function reportRate() {
  const now = performance.now();
  const deltaSec = (now - last) / 1000;
  dataRateCounter.textContent = `Rate: ${(count / deltaSec).toFixed(2)} updates/sec`;

  count = 0;
  last = now;
}

setInterval(reportRate, 1000);

window.electronAPI.onUpdateQuaternion(_ => {
  count++;
})