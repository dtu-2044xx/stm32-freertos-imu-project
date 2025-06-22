window.electronAPI.onUpdateQuaternion((value) => {
  const output = document.getElementById('output');
  output.value += formatQuaternion(value) + '\n';
  output.scrollTop = output.scrollHeight;
});

function formatQuaternion(q) {
  if (!(q instanceof Float32Array) || q.length !== 4) {
    throw new Error("Expected a Float32Array with 4 elements");
  }

  const labels = ['x', 'y', 'z', 'w'];
  // Format each component to 3 decimal places
  const parts = Array.from(q).map((val, idx) =>
    `${labels[idx]}:${val.toFixed(3)}`
  );

  return parts.join(' ');
}
