import IHTATrackingPython as tracking


tracker = tracking.Tracker(tracking.Tracker.Type.ART, "137.226.61.200")

def callback(data):
    for d in data:
        if d.valid:
            print(d.location)

tracker.registerCallback(callback)

while True:
    ...
