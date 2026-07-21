# ThingsBoard Configuration
## Create a New Device
If you already have a ThingsBoard account, create a new device, give it any name you like, then click the **Next: Credentials** button and save your token.
If you don't have a ThingsBoard account, go to the [official ThingsBoard website](https://thingsboard.cloud/signup) to sign up for one. It's free and allows you to upload and visualize your data.

<img src="../assets/add_new_device.png" alt="Add new device" width="35%">

## Configure Dashboard
Next, you need to create a new dashboard.

<img src="../assets/create_a_dashboard.png" alt="Create a dashboard" width="35%">

You will add a separate widget for each measurement. The recommended widget types (all available in the **Widgets Library**) are listed in the table below.

For each widget:

1. Click the **“Add new widget”** button.
2. Select the appropriate widget bundle from the left panel, then pick the specific card.
3. In the **Data** tab, set:
   - **Data source**: select your device from the list (or use an entity alias).
   - **Data key**: enter the exact telemetry key (e.g. `temperature_aht`).
   - **Label**: you can leave it default or customize it.
4. Switch to the **Advanced** tab if you want to adjust units, decimals, or color ranges (optional).
5. Click **Add** to place the widget on the dashboard.
6. Drag the widget to your preferred position and resize using the corner handles.

### Widgets to Add

| Measurement | Widget Bundle / Type | Data Key |
|-------------|----------------------|----------|
| Temperature | `IoT Hub`->`Cards & Info`->`Indoor temperature card` | `temperature_aht` |
| Humidity    | `IoT Hub`->`Cards & Info`->`Humidity card` | `humidity_aht` |
| Light       | `IoT Hub`->`Cards & Info`->`Indoor temperature card` (change label & icon) |`light` |
| PM1.0       | `IoT Hub`->`Cards & Info`->`PM2.5 card` (change label & key) | `pm1_0` |
| PM2.5       | `IoT Hub`->`Cards & Info`->`PM2.5 card` | `pm2_5` |
| PM10        | `IoT Hub`->`Cards & Info`->`PM10 card` | `pm10` |
| CO₂         | `IoT Hub`->`Cards & Info`->`CO2 card` | `co2` |
| Pressure    | `IoT Hub`->`Cards & Info`->`Horizontal pressure card` | `pressure` |

> **For Light**: The “Indoor temperature card” can be reused. After adding, click the widget’s gear icon (edit), go to the **Advanced** tab, set **Units** to `lx`, change the **Icon** to `lightbulb`, and update the label to “Light”.
>
> **For PM1.0**: The “PM2.5 card” is reused. Edit the widget and change the **Label** to “PM1.0”, and make sure the **Data key** is set to `pm1_0`. The unit (µg/m³) stays the same.