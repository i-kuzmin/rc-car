PORT = '/dev/cu.usbmodem101'

BUILD = '.build'
THD = 'thd'

ESP32C6_FQBN = 'esp32:esp32:esp32c6:CDCOnBoot=cdc'
ESP32C3_FQBN = 'esp32:esp32:esp32c3:CDCOnBoot=cdc'
ATTINY88_FQBN = 'at'

def esp32 fqbn, sketch, depends: []
  binary = "#{BUILD}/#{sketch}/#{sketch}.ino.bin"

  file binary  => ["#{sketch}/#{sketch}.ino"] + depends do
    sh "arduino-cli  compile #{sketch} --fqbn #{fqbn} --build-path #{BUILD}/#{sketch}"
  end

  task "#{sketch}:compile" => [binary]

  task "#{sketch}" => [binary] do
    sh "arduino-cli upload #{sketch} -p #{PORT} --fqbn #{fqbn} --build-path #{BUILD}/#{sketch}"
  end
end

def esp32c6 sketch, depends: []
  esp32 ESP32C6_FQBN, sketch, depends: depends
end

def esp32c3 sketch, depends: []
  esp32 ESP32C3_FQBN, sketch, depends: depends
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
  end
end


task :info, :name do |task, args|
  case args[:name]
  when 'esp32c6'
    sh "arduino-cli board details -b #{ESP32C6_FQBN}"
  when 'esp32c3'
    sh "arduino-cli board details -b #{ESP32C3_FQBN}"
  end
end

task :cat do
  sh "cat #{PORT}"
end

esp32c6 'blink'
esp32c6 'RF_tx'
esp32c6 'volt'
esp32c6 'oled' # -> "Adafruit SSD1306", "Adafruit NeoPixel"
esp32c3 'uat'
esp32c6 'ina226' # -> "INA226"

esp32c3 'sensor'

esp32c3 'rc-car'

task :default => [:list]
