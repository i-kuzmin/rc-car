#PORT = '/dev/cu.wchusbserial2140'
#PORT = '/dev/cu.wchusbserial21120'
#PORT = '/dev/cu.usbmodem21401'
PORT = '/dev/cu.wchusbserial2140'



BUILD = '.build'
THD = 'thd'

ESP32C6_FQBN = 'esp32:esp32:esp32c6:CDCOnBoot=cdc'
ESP32C3_FQBN = 'esp32:esp32:esp32c3:CDCOnBoot=cdc'
ATMEGA8_FQBN = 'MiniCore:avr:8:clock=16MHz_external,bootloader=no_bootloader'
ATTINY88_FQBN = 'mhetlive:avr:MHETtiny88'
NANO_FQBN = 'arduino:avr:nano:cpu=atmega328old'


def build fqbn, sketch, depends: [], upload: '', port: PORT
  binary = "#{BUILD}/#{sketch}/#{sketch}.ino.bin"

  file binary  => ["#{sketch}/#{sketch}.ino"] + depends do
    sh "arduino-cli  compile #{sketch} --fqbn #{fqbn} --build-path #{BUILD}/#{sketch}"
  end

  task "#{sketch}:compile" => [binary]

  task "#{sketch}:cat" do
    sh "cat #{port}"
  end

  task "#{sketch}" => [binary] do
    sh "arduino-cli upload #{sketch} -p #{port} --fqbn #{fqbn} #{upload} --build-path #{BUILD}/#{sketch}"
  end
end

def esp32c6 sketch, depends: []
  build ESP32C6_FQBN, sketch, depends: depends
end

def esp32c3 sketch, depends: [], port: PORT
  build ESP32C3_FQBN, sketch, depends: depends, port: port
end

def atmega8 sketch, depends: []
  build ATMEGA8_FQBN, sketch, depends: depends, upload: '--programmer arduinoasisp'
end

def attiny88 sketch, depends: []
  build ATTINY88_FQBN, sketch, depends: depends
end

def nano *args
  build NANO_FQBN, *args
end

task :list do
  sh "arduino-cli board list"
end

def lib_install name
  sh "arduino-cli lib install '#{name}'"
end

task :install, :name do |task, args|
  case args[:name]
  when 'tiny88'
    url = 'https://raw.githubusercontent.com/MHEtLive/arduino-boards-index/master/package_mhetlive_index.json'
    sh "arduino-cli --additional-urls #{url} core install mhetlive:avr"
  when 'tiny'
    url = 'https://mcudude.github.io/MicroCore/package_MCUdude_MicroCore_index.json'
    sh "arduino-cli core install MicroCore:avr --additional-urls #{url}"
  when 'esp'
    url = 'https://espressif.github.io/arduino-esp32/package_esp32_index.json'
    sh "arduino-cli core install esp32:esp32 --additional-urls #{url}"
  when 'libs'
    lib_install "Adafruit SSD1306"
    lib_install "Adafruit GFX Library"
    lib_install "Adafruit NeoPixel"
    lib_install "RadioHead"
    lib_install "INA226"
    lib_install "DFRobotDFPlayerMini"
    lib_install "EspSoftwareSerial"
  when 'TinyRF'
    install_TinyRF
  end
end

def install_TinyRF
  sh 'arduino-cli lib install --git-url https://github.com/pouriap/TinyRF.git'
end

task :info, :name do |task, args|
  case args[:name]
  when 'esp32c6'
    sh "arduino-cli board details -b #{ESP32C6_FQBN}"
  when 'esp32c3'
    sh "arduino-cli board details -b #{ESP32C3_FQBN}"
  when 'attiny88'
    sh "arduino-cli board details -b #{ATTINY88_FQBN}"
  end
end

task :setup_arduino_cli do
  sh "arduino-cli config set library.enable_unsafe_install true"
end

task :cat do
  sh "cat #{PORT}"
end

esp32c6 'blink'
esp32c3 'RF_tx', port:'/dev/cu.usbmodem21401'
esp32c6 'volt'
esp32c6 'oled' # -> "Adafruit SSD1306", "Adafruit NeoPixel"
esp32c3 'uat'
esp32c6 'ina226' # -> "INA226"

esp32c3 'sensor'
esp32c3 'df_mini'

#atmega8 'rc-car'
nano 'rc-car', port:'/dev/cu.wchusbserial21140'
nano 'RF_rx'
nano 'led'


task :default => ['rc-car']
