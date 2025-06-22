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
const camera = new THREE.PerspectiveCamera( 75, window.innerWidth / window.innerHeight, 0.1, 1000 );

const renderer = new THREE.WebGLRenderer({canvas, antialias: true});
renderer.setAnimationLoop( animate );

const geometry = new THREE.BoxGeometry( 1, 1, 1 );
const material = new THREE.MeshBasicMaterial( { color: 0x00ff00 } );
const cube = new THREE.Mesh( geometry, material );
scene.add( cube );

camera.position.z = 3;

window.electronAPI.onUpdateQuaternion((value) => {
    if (cube) {
        const quat = new THREE.Quaternion(...value)
        cube.quaternion.copy(quat);
    }
});


function animate() {
    resizeRendererToDisplaySize(renderer, camera);
    renderer.render( scene, camera );
}