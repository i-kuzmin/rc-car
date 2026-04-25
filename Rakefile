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


def build fqbn, sketch,
  depends: [],
  upload: '',
  port: PORT,
  thd: [],
  defs: [],
  verbose: false,
  clean: false

  binary = "#{BUILD}/#{sketch}/#{sketch}.ino.bin"


  file binary  => ["#{sketch}/#{sketch}.ino"] + depends do
    extra = ''
    extra += ' --build-property "compiler.cpp.extra_flags=\'' + defs.map{|v|"-D#{v}"}.join(' ') + '\'"' if !defs.empty?
    extra += ' -v' if verbose
    extra += ' --clean' if clean
    #sh "arduino-cli compile -j 0  #{sketch} --fqbn #{fqbn} --build-path #{BUILD}/#{sketch}"
    sh "arduino-cli compile#{extra} -j 0  #{sketch} --fqbn #{fqbn} --build-path #{BUILD}/#{sketch}"
  end

  task "#{sketch}:compile" => [binary]

  task "#{sketch}:cat" do
    sh "cat #{port}"
  end

  task "#{sketch}:clean" do
    sh "rm -rf #{BUILD}/#{sketch}"
  end

  thd.each do |name|
    task "#{sketch}:thd" => [name]
  end

  task "#{sketch}" => [binary] do
    sh "arduino-cli upload #{sketch} -p #{port} --fqbn #{fqbn} #{upload} --build-path #{BUILD}/#{sketch}"
  end
end

def esp32c6 *args
  build ESP32C6_FQBN, *args
end

def esp32c3 *args
  build ESP32C3_FQBN, *args
end

def atmega8 *args
  build ATMEGA8_FQBN, *args, upload: '--programmer arduinoasisp'
end

def attiny88 *args
  build ATTINY88_FQBN, *args
end

def nano *args
  build NANO_FQBN, *args
end

task :list do
  sh "arduino-cli board list"
end

# --------------------------------------------------------------------------------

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
    lib_install "Adafruit ADS1X15"
  when 'Adafruit ADS1X15'
    lib_install "Adafruit ADS1X15"
  when 'TinyRF'
    install_TinyRF
  end
end

def lib_install name
  sh "arduino-cli lib install '#{name}'"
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

# --------------------------------------------------------------------------------

def library name
  task name do
    sh "arduino-cli lib install '#{name}'"
  end
end

def library_git name, url
  task name do
    sh "arduino-cli lib install --git-url #{url}"
  end
end

library "Adafruit ADS1X15"
library "INA226"
library "RadioHead"
library "Adafruit NeoPixel"

library_git 'TinyRF', 'https://github.com/pouriap/TinyRF.git'

# --------------------------------------------------------------------------------

esp32c6 'blink'
esp32c3 'RF_tx', port:'/dev/cu.usbmodem21401'
esp32c6 'volt'
esp32c6 'oled' # -> "Adafruit SSD1306", "Adafruit NeoPixel"
esp32c3 'uat'
esp32c6 'ina226' # -> "INA226"

esp32c3 'sensor'
esp32c3 'df_mini'

#atmega8 'rc-car'

nano 'rc-car',
  port:'/dev/cu.wchusbserial2140',
  thd: ["RadioHead"],
  defs: ['RH_ASK_ARDUINO_USE_TIMER2'],
  clean: false, verbose: false

esp32c3 'rc',
  port:'/dev/cu.usbmodem101',
  thd:["Adafruit ADS1X15", "RadioHead"]


nano 'RF_rx'
nano 'led'

# --------------------------------------------------------------------------------

task :default => ['rc-car']
