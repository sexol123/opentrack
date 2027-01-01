<?xml version='1.0' encoding='utf-8'?>
<TS version="2.1" language="it_IT">
<context>
    <name>Form</name>
    <message>
        <source>Tracker settings</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Head Center Offset</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Right</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Forward</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Up</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source> mm</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Use only yaw and pitch while calibrating.
Don't roll or change position.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Start calibration</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Tuning / Debug</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Thread Count</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Number of threads. Can be used to balance the CPU load between the game and the tracker.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Internal Noise Filter</source>
        <translation>Filtro rumore interno</translation>
    </message>
    <message>
        <source>Low-light boost</source>
        <translation>Miglioramento scarsa luce</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>Modalità</translation>
    </message>
    <message>
        <source>Apply gamma and local contrast (CLAHE) enhancement before inference to improve tracking in dark rooms.</source>
        <translation>Applica correzione gamma e contrasto locale (CLAHE) prima dell’inferenza per migliorare il tracciamento in stanze buie.</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>Disattivato</translation>
    </message>
    <message>
        <source>Auto</source>
        <translation>Auto</translation>
    </message>
    <message>
        <source>Always on</source>
        <translation>Sempre attivo</translation>
    </message>
    <message>
        <source>Reset Gamma, Contrast (CLAHE), and Auto threshold to their default values.</source>
        <translation>Ripristina Gamma, Contrasto (CLAHE) e Soglia automatica ai valori predefiniti.</translation>
    </message>
    <message>
        <source>Default</source>
        <translation>Predefinito</translation>
    </message>
    <message>
        <source>Gamma</source>
        <translation>Gamma</translation>
    </message>
    <message>
        <source>Lower values brighten dark shadows more strongly (1.00 = no gamma).</source>
        <translation>Valori più bassi schiariscono maggiormente le ombre (1.00 = nessuna gamma).</translation>
    </message>
    <message>
        <source>Contrast (CLAHE)</source>
        <translation>Contrasto (CLAHE)</translation>
    </message>
    <message>
        <source>Local contrast enhancement strength (0.0 = disabled).</source>
        <translation>Intensità del contrasto locale (0.0 = disabilitato).</translation>
    </message>
    <message>
        <source>Auto threshold</source>
        <translation>Soglia automatica</translation>
    </message>
    <message>
        <source>Brightness threshold (0-255) below which Auto mode activates.</source>
        <translation>Soglia di luminosità (0-255) sotto la quale si attiva la modalità Auto.</translation>
    </message>
    <message>
        <source>Face Crop Options:</source>
        <translation>Opzioni ritaglio volto:</translation>
    </message>
    <message>
        <source>Show the image patch that the pose estimation model sees.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Show</source>
        <translation>Mostra</translation>
    </message>
    <message>
        <source>Smoothing Alpha</source>
        <translation>Fattore di smussamento</translation>
    </message>
    <message>
        <source>Amount of smoothing of the face region coordinates. Can help stabilize the pose.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Zoom</source>
        <translation>Zoom</translation>
    </message>
    <message>
        <source>Zoom factor for the face region. Applied before the patch is fed into the pose estimation model. There is a sweet spot near 1.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Select the pose network. Changes take affect on the next tracker start</source>
        <translation>Seleziona la rete di posa. Le modifiche avranno effetto al prossimo avvio del tracker.</translation>
    </message>
    <message>
        <source>Select Pose Net ONNX</source>
        <translation>Seleziona modello ONNX</translation>
    </message>
    <message>
        <source>&lt;the pose net file&gt;</source>
        <translation>&lt;file della rete di posa&gt;</translation>
    </message>
    <message>
        <source>Camera Configuration</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Diagonal FOV</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Camera name</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Field of view. Needed to transform the pose to world coordinates.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>The requested resolution for cases where the camera delivers maximum frame rate only for a particular resolution. The image may still be downscaled to the internal resolution.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Resolution</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Requested video frame rate. Actual setting may not be supported by the camera.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Frames per second</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>MJPEG</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Camera settings</source>
        <translation type="unfinished" />
    </message>
</context>
<context>
    <name>neuralnet_tracker_ns::NeuralNetDialog</name>
    <message>
        <source>Default</source>
        <translation>Predefinito</translation>
    </message>
    <message>
        <source>Tracker Offline</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>%1x%2 @ %3 FPS / Inference: %4 ms</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>%1 yaw samples. Yaw more to %2 samples for stable calibration.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>%1 pitch samples. Pitch more to %2 samples for stable calibration.</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>%1 samples. Over %2, good!</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Stop calibration</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Start calibration</source>
        <translation type="unfinished" />
    </message>
    <message>
        <source>Select Pose Net ONNX</source>
        <translation>Seleziona modello ONNX</translation>
    </message>
    <message>
        <source>ONNX Files (*.onnx)</source>
        <translation>File ONNX (*.onnx)</translation>
    </message>
</context>
</TS>