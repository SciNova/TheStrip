import os
import struct
import sys
import ffmpeg

sys.path.append(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'kernal', 'py'))
from config import SAMPLERATE

for path in sys.argv[1:]:
	name = os.path.splitext(os.path.basename(path))[0]
	out = name + '.h'
	data, _ = (
		ffmpeg
		.input(path)
		.output('pipe:', format='s16le', acodec='pcm_s16le', ac=1, ar=SAMPLERATE)
		.run(capture_stdout=True, capture_stderr=True)
	)
	samples = struct.unpack('<%dh' % (len(data) // 2), data)
	with open(out, 'w') as f:
		f.write('const int16_t %s[] = {\n' % name)
		for i in range(0, len(samples), 16):
			f.write('\t' + ', '.join('0x%04x' % (s & 0xffff) for s in samples[i:i + 16]) + ',\n')
		f.write('};\n')
	print(out, len(samples), 'samples')
	out = name + '.js'
	with open(out, 'w') as f:
		f.write('export const %s = new Int16Array([\n' % name)
		for i in range(0, len(samples), 16):
			f.write('\t' + ', '.join('0x%04x' % (s & 0xffff) for s in samples[i:i + 16]) + ',\n')
		f.write(']);\n')
	print(out, len(samples), 'samples')
	out = name + '.py'
	with open(out, 'w') as f:
		f.write('%s = [\n' % name)
		for i in range(0, len(samples), 16):
			f.write('\t' + ', '.join('0x%04x' % (s & 0xffff) for s in samples[i:i + 16]) + ',\n')
		f.write(']\n')
	print(out, len(samples), 'samples')
