"""Offline controller test. Does not open devices or generate system events."""
import sys
from pathlib import Path
from unittest.mock import Mock, patch
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'PC'))
import serial_pad as pad

assert pad.parse(b'G404,-100,35,7\r\n') == {37, 90, 88, 32}
assert pad.parse(b'G404,36,-36,0\n') == {39, 38}
assert pad.parse(b'G404,0,0,0\n') == set()
for line in [b'G404,0,0,256\n', b'G404,0,101,2\n', b'P404,0,0,1\n', b'G404,0,0,0']:
    assert pad.parse(line) is None

user, port = Mock(), Mock()
user.GetAsyncKeyState.side_effect = [0, 0, 0, 0x8000]
port.read_until.side_effect = [b'G404,90,0,0\n', b'', b'G404,0,0,1\n']
with patch.object(pad.time, 'monotonic', side_effect=[0, 0.05, 0.4, 0.5]):
    pad.run(port, user)
assert [(c.args[0], c.args[2]) for c in user.keybd_event.call_args_list] == [
    (39, 1), (39, 3), (90, 0), (90, 2)]
print('Serial parsing, timeout, key release and escape passed.')
