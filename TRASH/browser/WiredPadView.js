import { PcbPanelModel, PANEL_CLASSES } from './Panel.js';

export class WiredPadView {
	static _svgs = {};

	constructor(container, pad) {
		this.container = container;
		this.pad = pad;
		this.panel = null;
	}

	update() {
	}

	async loadSVG(model) {
		if (model === PcbPanelModel.NONE) {
			return '';
		}
		if (!WiredPadView._svgs[model]) {
			const res = await fetch(`/svg/panels/${model}.svg`);
			WiredPadView._svgs[model] = await res.text();
		}
		return WiredPadView._svgs[model];
	}

	async render() {
		const model = this.panel ? this.panel.model : PcbPanelModel.NONE;
		const hasPanel = model !== PcbPanelModel.NONE;

		const panelDiv = this.container.querySelector('div:not(.systemRow)');
		panelDiv.innerHTML = await this.loadSVG(model);
		panelDiv.style.display = hasPanel ? 'block' : 'none';

		const systemRow = this.container.querySelector('.systemRow');
		systemRow.style.display = hasPanel ? 'flex' : 'none';
		const svg = panelDiv.querySelector('svg');
		systemRow.style.width = svg ? `${svg.getBoundingClientRect().width}px` : '';
	}

	nextPanel() {
		const models = Object.values(PcbPanelModel);
		const currentName = this.panel ? this.panel.model : PcbPanelModel.NONE;
		const idx = models.indexOf(currentName);
		const next = models[(idx + 1) % models.length];

		if (next === PcbPanelModel.NONE) {
			this.panel = null;
		} else {
			const PanelClass = PANEL_CLASSES[next];
			this.panel = new PanelClass();
		}
		this.update();
	}

	prevPanel() {
		const models = Object.values(PcbPanelModel);
		const currentName = this.panel ? this.panel.model : PcbPanelModel.NONE;
		const idx = models.indexOf(currentName);
		const prev = models[(idx - 1 + models.length) % models.length];

		if (prev === PcbPanelModel.NONE) {
			this.panel = null;
		} else {
			const PanelClass = PANEL_CLASSES[prev];
			this.panel = new PanelClass();
		}
		this.update();
	}
}
