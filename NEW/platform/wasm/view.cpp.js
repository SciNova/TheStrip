Module.onRuntimeInitialized = () => {
	const stripDom = document.getElementById('strip');
	const pixelElements = [];
	let pixelsPtr = 0;

	function update() {
		if (pixelElements.length === 0) {
			const resolution = Module.ccall('get_resolution', 'number', [], []);
			if (resolution === 0) {
				requestAnimationFrame(update);
				return;
			}
			pixelsPtr = Module.ccall('get_pixels', 'number', [], []);
			for (let i = 0; i < resolution; i++) {
				const div = document.createElement('div');
				div.className = 'pixel';
				stripDom.appendChild(div);
				pixelElements.push(div);
			}
		}
		for (let i = 0; i < pixelElements.length; i++) {
			const base = pixelsPtr + i * 4;
			const r = Module.HEAPU8[base + 1];
			const g = Module.HEAPU8[base + 2];
			const b = Module.HEAPU8[base + 3];
			pixelElements[i].style.backgroundColor = `rgb(${r}, ${g}, ${b})`;
		}
		requestAnimationFrame(update);
	}
	requestAnimationFrame(update);
};
