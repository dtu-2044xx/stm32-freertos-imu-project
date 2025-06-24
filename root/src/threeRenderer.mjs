import * as THREE from 'three';

function resizeRendererToDisplaySize(renderer, camera) {
  const canvas = renderer.domElement;
  const width = canvas.clientWidth;
  const height = canvas.clientHeight;

  if (canvas.width !== width || canvas.height !== height) {
    renderer.setSize(width, height, false);
    camera.aspect = width/height;
    camera.updateProjectionMatrix();
  }
}

const canvas = document.getElementById('threeCanvas');

const scene = new THREE.Scene();
const camera = new THREE.PerspectiveCamera( 50, window.innerWidth / window.innerHeight, 0.1, 1000 );

const renderer = new THREE.WebGLRenderer({canvas, antialias: true});
renderer.setClearColor(0xffffff, 1);
renderer.setAnimationLoop( animate );

const geometry = new THREE.BoxGeometry( 1, 1, 1 );
const materials = [
  new THREE.MeshBasicMaterial({ color: 0xff0000 }), // right
  new THREE.MeshBasicMaterial({ color: 0x00ff00 }), // left
  new THREE.MeshBasicMaterial({ color: 0x0000ff }), // top
  new THREE.MeshBasicMaterial({ color: 0xffff00 }), // bottom
  new THREE.MeshBasicMaterial({ color: 0xff00ff }), // front
  new THREE.MeshBasicMaterial({ color: 0x00ffff })  // back
];
const cube = new THREE.Mesh( geometry, materials );
scene.add( cube );

// Add near the scene setup
const ambient = new THREE.AmbientLight(0xffffff, 0.5);
scene.add(ambient);

const dir = new THREE.DirectionalLight(0xffffff, 1);
dir.position.set(5, 5, 5);
scene.add(dir);

camera.position.z = 3;
camera.lookAt(cube.position);

window.electronAPI.onUpdateQuaternion((value) => {
    if (cube) {
        const quat = new THREE.Quaternion(...value)
        if (quat.length() > 0.8 && quat.length() < 1.2) cube.quaternion.copy(quat);
    }
});


function animate() {
    resizeRendererToDisplaySize(renderer, camera);
    renderer.render( scene, camera );
}


