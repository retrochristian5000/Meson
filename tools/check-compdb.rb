# SPDX-License-Identifier: Apache-2.0
# Copyright 2026 WHP contributors

require 'json'

# Inspect Ninja's compilation database without executing its command strings.
if ARGV.length != 1
  warn 'Usage: ruby check-compdb.rb PATH/compile_commands.json'
  exit 2
end

begin
  records = JSON.parse(File.binread(ARGV[0]), create_additions: false)
  unless records.is_a?(Array)
    raise ArgumentError, 'Compilation database must be a JSON array'
  end
  records.each_with_index do |record, index|
    unless record.is_a?(Hash) && %w[directory file command].all? { |key| record[key].is_a?(String) }
      raise ArgumentError, "Invalid Ninja compilation database entry #{index}"
    end
  end
  puts "Valid Ninja compilation database: #{records.length} entries"
rescue JSON::ParserError, SystemCallError, ArgumentError => error
  warn "Compilation database check failed: #{error.message}"
  exit 1
end
