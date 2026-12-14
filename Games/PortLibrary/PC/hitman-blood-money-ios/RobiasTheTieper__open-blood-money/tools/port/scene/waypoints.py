import math

from tools.port.scene import prp

SCRIPTS = {"arrive": "waypointnotify", "wait": "wait", "look": "lookaround"}


def validate(actions, count):
    if not isinstance(actions, dict):
        raise ValueError("Patrol stop actions need a waypoint index.")
    allowed = {str(i) for i in range(count)}
    for key, action in actions.items():
        if key not in allowed:
            raise ValueError("A patrol action refers to a missing stop.")
        if not isinstance(action, dict) or action.get("type") not in SCRIPTS:
            raise ValueError("Choose Arrive, Wait or Look around for the stop.")
        yaw = action.get("yaw", 0)
        if type(yaw) not in (int, float) or not math.isfinite(yaw) or abs(yaw) > 100000:
            raise ValueError("Give the patrol stop a finite facing angle.")
        if action["type"] == "wait" and (type(action.get("seconds")) not in (int, float) or not .1 <= action["seconds"] <= 300):
            raise ValueError("A patrol wait can last from 0.1 to 300 seconds.")
        if action["type"] == "look" and (type(action.get("turns")) is not int or not 1 <= action["turns"] <= 12):
            raise ValueError("Choose 1 to 12 looks at the patrol stop.")


def compiled_actions(actor, stop_indices):
    return {str(stop_indices[int(stop)]): action for stop, action in actor.get("stopActions", {}).items()}


def controller(action):
    action_type = action["type"]
    if action_type == "wait":
        settings = dict(waitDuration=action["seconds"])
    elif action_type == "look":
        settings = dict(repeatCount=action["turns"], turnToUseable=1)
    else:
        settings = dict(notifyCode=0)
    name = "alllevels\\useable\\useable_" + SCRIPTS[action_type]
    return prp.Controller("ScriptC", prp.new_script(name, settings))
