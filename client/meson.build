executable('chat_client', ['main.cpp', 'chat_client.cpp'],
  include_directories: include_directories('../include'),
  dependencies: [
    dependency('asio', fallback: ['asio', 'asio_dep']),
    dependency('nlohmann_json', fallback: ['nlohmann_json', 'nlohmann_json_dep'])
    ]
)

