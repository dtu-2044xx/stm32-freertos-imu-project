window.serial.onData((data) => {
  const output = document.getElementById('output');
  output.value += data + '\n';
  output.scrollTop = output.scrollHeight;
});
