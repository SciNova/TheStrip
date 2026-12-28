// The strip as lit boxes in a three.js scene, drawn from the pixels it is given.
export class StripView3D {
	constructor(container, resolution, isComposeActive, density = 144) {
		this.container = container;
		this.resolution = resolution;
		this.isComposeActive = isComposeActive;
		this.pixelElements = [];

		this.scene = new THREE.Scene();
		this.scene.background = new THREE.Color(0x202020);

		this.camera = new THREE.PerspectiveCamera(
			60,
			container.clientWidth / container.clientHeight,
			0.5,
			5000
		);

		const LED_PITCH_MM = 1000 / density;
		const stripCenter = (this.resolution - 1) / 2 * LED_PITCH_MM;

		this.stripGroup = new THREE.Group();
		this.stripGroup.position.z = -stripCenter;
		this.scene.add(this.stripGroup);

		const backingGeometry = new THREE.BoxGeometry(6, 0.25, this.resolution * LED_PITCH_MM);
		const backingMaterial = new THREE.MeshStandardMaterial({ color: 0x000000 });
		const backing = new THREE.Mesh(backingGeometry, backingMaterial);
		backing.position.y = -0.375;
		this.stripGroup.add(backing);

		for (let i = 0; i < this.resolution; i++) {
			const geometry = new THREE.BoxGeometry(5, 0.5, 5);

			const sideMaterial = new THREE.MeshStandardMaterial({
				color: 0x808080,
				metalness: 0.3,
				roughness: 0.7,
				emissive: 0x000000
			});
			const topMaterial = new THREE.MeshBasicMaterial({ color: 0x000000 });
			const bottomMaterial = sideMaterial.clone();

			const materials = [sideMaterial, sideMaterial, topMaterial, bottomMaterial, sideMaterial, sideMaterial];
			const led = new THREE.Mesh(geometry, materials);
			led.position.z = -i * LED_PITCH_MM + stripCenter;
			this.stripGroup.add(led);
			this.pixelElements.push({
				mesh: led,
				topMaterial: topMaterial,
				sideMaterial: sideMaterial
			});
		}

		this.cameraTheta = 0;
		this.cameraPhi = 65.0 / 180.0 * Math.PI;
		this.cameraRadius = 250;

		this.lookAtPoint = new THREE.Vector3(0, 0, -stripCenter);

		this.renderer = new THREE.WebGLRenderer({ antialias: true, preserveDrawingBuffer: true });
		this.renderer.setSize(container.clientWidth, container.clientHeight);
		container.appendChild(this.renderer.domElement);

		const directionalLight = new THREE.DirectionalLight(0xffffff, 0.8);
		directionalLight.position.set(0, 150, 0);
		this.scene.add(directionalLight);

		const ambientLight = new THREE.AmbientLight(0x404040, 0.6);
		this.scene.add(ambientLight);

		const fillLight = new THREE.DirectionalLight(0xffffff, 0.4);
		fillLight.position.set(0, 50, -100);
		this.scene.add(fillLight);

		this.cameraLight = new THREE.PointLight(0xffffff, 0.3, 500);
		this.scene.add(this.cameraLight);

		this.updateCameraPosition();

		this.keyState = {
			ArrowLeft: false,
			ArrowRight: false,
			ArrowUp: false,
			ArrowDown: false,
			Shift: false,
			Control: false
		};

		this.handleKeyDown = (e) => {
			if (!this.isComposeActive()) return;
			if (this.keyState.hasOwnProperty(e.key)) {
				this.keyState[e.key] = true;
				e.preventDefault();
			}
		};

		this.handleKeyUp = (e) => {
			if (!this.isComposeActive()) return;
			if (this.keyState.hasOwnProperty(e.key)) {
				this.keyState[e.key] = false;
				e.preventDefault();
			}
		};

		this.handleModifierChange = (e) => {
			if (!this.isComposeActive()) return;
			this.keyState.Shift = e.shiftKey;
			this.keyState.Control = e.ctrlKey;
		};

		document.addEventListener('keydown', this.handleKeyDown);
		document.addEventListener('keyup', this.handleKeyUp);
		document.addEventListener('keydown', this.handleModifierChange);
		document.addEventListener('keyup', this.handleModifierChange);

		this.handleResize = () => {
			const width = this.container.clientWidth;
			const height = this.container.clientHeight;
			if (width === 0 || height === 0) return;
			this.camera.aspect = width / height;
			this.camera.updateProjectionMatrix();
			this.renderer.setSize(width, height);
		};
		this.resizeObserver = new ResizeObserver(this.handleResize);
		this.resizeObserver.observe(container);

		// in compose mode, the fingers do what the arrows do: one finger moves the
		// strip, two fingers dragging turn and tilt it, pinching zooms, twisting tilts it sideways
		this.touches = null;
		this.handleTouch = (e) => {
			if (!this.isComposeActive()) {
				this.touches = null;
				return;
			}
			e.preventDefault();
			const touches = [...e.touches].map((t) => ({ x: t.clientX, y: t.clientY }));
			if (e.type === 'touchmove' && this.touches && this.touches.length === touches.length) {
				this.handleGesture(this.touches, touches);
			}
			this.touches = touches.length ? touches : null;
		};
		for (const type of ['touchstart', 'touchmove', 'touchend', 'touchcancel']) {
			this.renderer.domElement.addEventListener(type, this.handleTouch, { passive: false });
		}

		this.renderer.render(this.scene, this.camera);
	}

	handleGesture(before, after) {
		const height = this.container.clientHeight || 1;
		const width = this.container.clientWidth || 1;

		if (after.length === 1) {
			const scale = this.cameraRadius / height;
			this.stripGroup.position.x += (after[0].x - before[0].x) * scale;
			this.stripGroup.position.y -= (after[0].y - before[0].y) * scale;
			return;
		}

		const centre = (t) => ({ x: (t[0].x + t[1].x) / 2, y: (t[0].y + t[1].y) / 2 });
		const distance = (t) => Math.hypot(t[1].x - t[0].x, t[1].y - t[0].y);
		const angle = (t) => Math.atan2(t[1].y - t[0].y, t[1].x - t[0].x);

		const a = centre(before);
		const b = centre(after);
		this.stripGroup.rotation.y += (b.x - a.x) / width * Math.PI;
		this.stripGroup.rotation.x += (b.y - a.y) / height * Math.PI;

		const spread = distance(after);
		if (spread > 0) {
			this.cameraRadius = Math.max(50, this.cameraRadius * distance(before) / spread);
			this.updateCameraPosition();
		}

		let twist = angle(after) - angle(before);
		if (twist > Math.PI) twist -= 2 * Math.PI;
		if (twist < -Math.PI) twist += 2 * Math.PI;
		this.stripGroup.rotation.z -= twist;
	}

	updateCameraPosition() {
		const x = this.cameraRadius * Math.sin(this.cameraPhi) * Math.sin(this.cameraTheta);
		const y = this.cameraRadius * Math.cos(this.cameraPhi);
		const z = this.cameraRadius * Math.sin(this.cameraPhi) * Math.cos(this.cameraTheta);

		this.camera.position.set(
			this.lookAtPoint.x + x,
			this.lookAtPoint.y + y,
			this.lookAtPoint.z + z
		);

		this.camera.lookAt(this.lookAtPoint);

		if (this.cameraLight) {
			this.cameraLight.position.copy(this.camera.position);
		}

		this.updateLightPositions();
	}

	updateLightPositions() {
		const directionalLight = this.scene.children.find(child =>
			child instanceof THREE.DirectionalLight && child.position.y === 150
		);
		if (directionalLight) {
			directionalLight.position.set(
				this.camera.position.x,
				this.camera.position.y + 50,
				this.camera.position.z + 75
			);
			directionalLight.target.position.copy(this.stripGroup.position);
			directionalLight.target.updateMatrixWorld();
		}

		const fillLight = this.scene.children.find(child =>
			child instanceof THREE.DirectionalLight && child.position.z === -100
		);
		if (fillLight) {
			fillLight.position.set(
				this.lookAtPoint.x,
				this.lookAtPoint.y + 50,
				this.lookAtPoint.z - 100
			);
			fillLight.target.position.copy(this.stripGroup.position);
			fillLight.target.updateMatrixWorld();
		}
	}

	handleControls() {
		if (!this.isComposeActive()) return;

		const moveSpeed = 2.5;
		const rotateSpeed = 0.02;
		const zoomSpeed = 5.0;

		if (!this.keyState.Shift && !this.keyState.Control) {
			if (this.keyState.ArrowLeft) {
				this.stripGroup.position.x -= moveSpeed;
			}
			if (this.keyState.ArrowRight) {
				this.stripGroup.position.x += moveSpeed;
			}
			if (this.keyState.ArrowUp) {
				this.stripGroup.position.y += moveSpeed;
			}
			if (this.keyState.ArrowDown) {
				this.stripGroup.position.y -= moveSpeed;
			}
		}

		if (this.keyState.Shift && !this.keyState.Control) {
			if (this.keyState.ArrowLeft) {
				this.stripGroup.rotation.y -= rotateSpeed;
			}
			if (this.keyState.ArrowRight) {
				this.stripGroup.rotation.y += rotateSpeed;
			}
			if (this.keyState.ArrowUp) {
				this.stripGroup.rotation.x -= rotateSpeed;
			}
			if (this.keyState.ArrowDown) {
				this.stripGroup.rotation.x += rotateSpeed;
			}
		}

		if (this.keyState.Control && !this.keyState.Shift) {
			if (this.keyState.ArrowUp) {
				this.cameraRadius = Math.max(50, this.cameraRadius - zoomSpeed);
			}
			if (this.keyState.ArrowDown) {
				this.cameraRadius += zoomSpeed;
			}

			if (this.keyState.ArrowUp || this.keyState.ArrowDown) {
				this.updateCameraPosition();
			}

			if (this.keyState.ArrowLeft) {
				this.stripGroup.rotation.z -= rotateSpeed;
			}
			if (this.keyState.ArrowRight) {
				this.stripGroup.rotation.z += rotateSpeed;
			}
		}
	}

	begin() {}

	// colors: one 0xRRGGBB per pixel
	update(colors) {
		for (let i = 0; i < this.resolution; i++) {
			const packed = colors[i];
			this.pixelElements[i].topMaterial.color.setHex(packed);

			this.pixelElements[i].sideMaterial.color.setHex(packed);
		}

		this.handleControls();
		this.renderer.render(this.scene, this.camera);
	}

	cleanup() {
		this.resizeObserver.disconnect();

		document.removeEventListener('keydown', this.handleKeyDown);
		document.removeEventListener('keyup', this.handleKeyUp);
		document.removeEventListener('keydown', this.handleModifierChange);
		document.removeEventListener('keyup', this.handleModifierChange);

		if (this.renderer && this.container && this.container.contains(this.renderer.domElement)) {
			this.container.removeChild(this.renderer.domElement);
		}
	}
}
