import { Settings as CoreSettings } from '../../core/Settings.js';

export class Settings extends CoreSettings {
	async load() {
		const response = await fetch('/var/settings.json');
		if (!response.ok) {
			return;
		}
		const data = await response.json();
		for (let i = 0; i < this.apps.length; i++) {
			this.apps[i] = data.apps[i];
		}
	}
}
